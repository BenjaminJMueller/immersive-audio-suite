#include <doctest/doctest.h>
#include <rk/mackie.hpp>

#include <random>
#include <string>
#include <vector>

using namespace rk::mackie;

namespace {

std::vector<uint8_t> feed(Unit& u, std::vector<uint8_t> msg) { return u.handle(msg.data(), msg.size()); }

/// What the DAW sends to write `text` into the display at `offset`.
std::vector<uint8_t> display(int offset, const std::string& text, uint8_t model = 0x14) {
    std::vector<uint8_t> m{0xf0, 0x00, 0x00, 0x66, model, 0x12, (uint8_t)offset};
    for (char c : text) m.push_back((uint8_t)c);
    m.push_back(0xf7);
    return m;
}

std::string pad7(const std::string& s) { return (s + "       ").substr(0, 7); }

} // namespace

TEST_CASE("Mackie: handshake answers like a Mackie Control or an XT") {
    Unit main(false, 1234567), xt(true, 42);
    CHECK_FALSE(main.online());
    const auto q = feed(main, {0xf0, 0x00, 0x00, 0x66, 0x14, 0x00, 0xf7});
    REQUIRE(q.size() == 18);
    CHECK(q[0] == 0xf0);
    CHECK(q[4] == 0x14);
    CHECK(q[5] == 0x01);
    CHECK(std::string(q.begin() + 6, q.begin() + 13) == "1234567");
    CHECK(q.back() == 0xf7);
    CHECK(main.online());

    std::vector<uint8_t> hostReply{0xf0, 0x00, 0x00, 0x66, 0x15, 0x02, '0', '0', '0', '0', '0', '4', '2', 1, 2, 3, 4, 0xf7};
    const auto c = feed(xt, hostReply);
    REQUIRE(c.size() == 14);
    CHECK(c[4] == 0x15);
    CHECK(c[5] == 0x03);
    CHECK(std::string(c.begin() + 6, c.begin() + 13) == "0000042");

    const auto v = feed(main, {0xf0, 0x00, 0x00, 0x66, 0x14, 0x13, 0x00, 0xf7});
    REQUIRE(v.size() > 7);
    CHECK(v[5] == 0x14);
}

TEST_CASE("Mackie: names, mute and solo per channel") {
    Unit u;
    std::string row;
    for (const char* n : {"Bass", "Gtr L", "Vocal", "", "Audio1", "Audio2", "Kick", "Snare"}) row += pad7(n);
    feed(u, display(0, row));
    CHECK(u.strip(0).name == "Bass");
    CHECK(u.strip(1).name == "Gtr L");
    CHECK(u.strip(3).name.empty());
    CHECK(u.strip(7).name == "Snare");

    const uint32_t r0 = u.revision();
    feed(u, {0x90, 0x10 + 2, 0x7f}); // mute LED of channel 3
    feed(u, {0x90, 0x08 + 5, 0x7f}); // solo LED of channel 6
    CHECK(u.strip(2).mute);
    CHECK_FALSE(u.strip(2).solo);
    CHECK(u.strip(5).solo);
    CHECK(u.revision() > r0);
    feed(u, {0x90, 0x10 + 2, 0x01}); // blinking counts as on
    CHECK(u.strip(2).mute);
    feed(u, {0x90, 0x10 + 2, 0x00});
    CHECK_FALSE(u.strip(2).mute);
    feed(u, {0x80, 0x08 + 5, 0x40}); // note off
    CHECK_FALSE(u.strip(5).solo);

    // Partial display update: only channel 2 changes.
    feed(u, display(7, pad7("Git")));
    CHECK(u.strip(1).name == "Git");
    CHECK(u.strip(2).name == "Vocal");
    // The lower row (values) does not touch the names.
    const uint32_t r1 = u.revision();
    feed(u, display(56, "  -12  "));
    CHECK(u.revision() == r1);
    CHECK(u.strip(0).name == "Bass");

    // Going offline forgets everything.
    feed(u, {0x90, 0x10, 0x7f});
    feed(u, {0xf0, 0x00, 0x00, 0x66, 0x14, 0x0f, 0x7f, 0xf7});
    CHECK_FALSE(u.strip(0).mute);
    CHECK(u.strip(0).name.empty());
    CHECK_FALSE(u.online());
}

TEST_CASE("Mackie: hostile input never breaks a unit") {
    Unit u;
    CHECK(u.handle(nullptr, 5).empty());
    feed(u, display(111, "abcdefgh"));     // runs past the end
    feed(u, display(200, "x"));            // offset outside
    feed(u, {0xf0, 0x00, 0x00, 0x66, 0x14}); // cut off
    feed(u, {0xf0, 0x00, 0x00, 0x66, 0x14, 0x12, 0xf7});
    feed(u, {0x90, 0x7f});
    std::mt19937 rng(7);
    for (int i = 0; i < 20000; ++i) {
        std::vector<uint8_t> m((size_t)(rng() % 40));
        for (auto& b : m) b = (uint8_t)rng();
        if (!m.empty() && rng() % 2) m[0] = 0xf0;
        if (m.size() > 4 && rng() % 2) { m[1] = 0; m[2] = 0; m[3] = 0x66; m[4] = 0x14; m.back() = 0xf7; }
        u.handle(m.data(), m.size());
    }
    for (int s = 0; s < kStrips; ++s) CHECK(u.strip(s).name.size() <= (size_t)kNameChars);
    CHECK(u.strip(-1).name.empty());
    CHECK(u.strip(8).name.empty());
}

TEST_CASE("Mackie: display names fit track names") {
    CHECK(matchScore("Bass", "Bass") == 3);
    CHECK(matchScore("Audio1", "Audio 1") == 3);
    CHECK(matchScore("LeadVo", "Lead Vocals") == 2);
    CHECK(matchScore("LdVcls", "Lead Vocals") == 1);
    CHECK(matchScore("Audi12", "Audio 12") == 1);
    CHECK(matchScore("Audi12", "Audio 1") == 0);
    CHECK(matchScore("Strch", "Streicher") == 1);
    CHECK(matchScore("Floete", "Fl\xc3\xb6te") == 3); // Flöte written with oe
    CHECK(matchScore("Flote", "Fl\xc3\xb6te") == 3);
    CHECK(matchScore("Kick", "Snare") == 0);
    CHECK(matchScore("", "Snare") == 0);
    CHECK(matchScore("K", "Kick") == 0); // one letter says nothing
}

TEST_CASE("Mackie: tracks find their channels") {
    std::vector<Strip> strips{
        {"Audio1", true, false}, {"Audi12", false, true}, {"LeadVo", false, false}, {"", true, true},
        {"Git", true, false}, {"Git", true, false}, {"Bass", false, false}, {"Bass", true, false},
    };
    const auto r = resolve(strips, {"Audio 1", "Audio 12", "Lead Vocals", "Gitarre", "Git", "Bass", "Kein Kanal"});
    REQUIRE(r.size() == 7);
    CHECK(r[0].known);
    CHECK(r[0].mute);
    CHECK_FALSE(r[0].solo);
    CHECK(r[1].known); // not fooled by "Audio1" being a prefix
    CHECK(r[1].solo);
    CHECK_FALSE(r[1].mute);
    CHECK(r[2].known);
    CHECK_FALSE(r[2].mute);
    CHECK_FALSE(r[3].known); // the two "Git" channels went to the exact match "Git"
    CHECK(r[4].known);      // two channels named "Git" that agree
    CHECK(r[4].mute);
    CHECK_FALSE(r[5].known); // two channels named "Bass" that disagree: unknown, not guessed
    CHECK_FALSE(r[6].known);

    CHECK(resolve({}, {"A"}).size() == 1);
    CHECK(resolve(strips, {}).empty());
}
