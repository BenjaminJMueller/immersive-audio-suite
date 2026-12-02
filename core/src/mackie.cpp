#include "rk/mackie.hpp"

#include <algorithm>

namespace rk::mackie {
namespace {

constexpr uint8_t kModelMain = 0x14;
constexpr uint8_t kModelExtender = 0x15;

// SysEx commands (DAW -> surface unless noted).
constexpr uint8_t kDeviceQuery = 0x00;
constexpr uint8_t kHostConnectionQuery = 0x01; // surface -> DAW
constexpr uint8_t kHostConnectionReply = 0x02;
constexpr uint8_t kConnectionConfirm = 0x03;   // surface -> DAW
constexpr uint8_t kGoOffline = 0x0f;
constexpr uint8_t kDisplay = 0x12;
constexpr uint8_t kVersionRequest = 0x13;
constexpr uint8_t kVersionReply = 0x14;        // surface -> DAW
constexpr uint8_t kAllLedsOff = 0x62;
constexpr uint8_t kReset = 0x63;

// Note numbers of the LEDs in the channel strips.
constexpr int kSoloNote = 0x08;
constexpr int kMuteNote = 0x10;

std::string trimmed(const char* p, int n) {
    std::string s(p, (size_t)n);
    for (char& c : s)
        if ((unsigned char)c < 0x20 || (unsigned char)c > 0x7e) c = ' ';
    const auto a = s.find_first_not_of(' ');
    if (a == std::string::npos) return {};
    const auto b = s.find_last_not_of(' ');
    return s.substr(a, b - a + 1);
}

/// Lower-case letters and digits only. Umlauts and ß become `a`/`o`/`u`/`s`, or with
/// `long` set `ae`/`oe`/`ue`/`ss`, so either way a DAW writes them still fits.
std::string normalise(const std::string& s, bool longForm) {
    std::string r;
    for (size_t i = 0; i < s.size(); ++i) {
        const unsigned char c = (unsigned char)s[i];
        if (c < 0x80) {
            if (c >= 'A' && c <= 'Z') r += (char)(c - 'A' + 'a');
            else if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) r += (char)c;
            continue;
        }
        if (c == 0xc3 && i + 1 < s.size()) { // two-byte UTF-8 of Latin-1 letters
            const unsigned char d = (unsigned char)s[i + 1];
            ++i;
            switch (d) {
            case 0x84: case 0xa4: r += longForm ? "ae" : "a"; break; // Ä ä
            case 0x96: case 0xb6: r += longForm ? "oe" : "o"; break; // Ö ö
            case 0x9c: case 0xbc: r += longForm ? "ue" : "u"; break; // Ü ü
            case 0x9f: r += longForm ? "ss" : "s"; break;            // ß
            default:
                if (d >= 0x80 && d <= 0x85) r += 'a';      // À..Å
                else if (d >= 0xa0 && d <= 0xa5) r += 'a'; // à..å
                else if ((d >= 0x88 && d <= 0x8b) || (d >= 0xa8 && d <= 0xab)) r += 'e';
                else if ((d >= 0x8c && d <= 0x8f) || (d >= 0xac && d <= 0xaf)) r += 'i';
                else if ((d >= 0x92 && d <= 0x95) || (d >= 0xb2 && d <= 0xb5)) r += 'o';
                else if ((d >= 0x99 && d <= 0x9b) || (d >= 0xb9 && d <= 0xbb)) r += 'u';
                else if (d == 0x87 || d == 0xa7) r += 'c';
                else if (d == 0x91 || d == 0xb1) r += 'n';
                break;
            }
        }
        // Other non-ASCII bytes cannot appear on the display: left out.
    }
    return r;
}

int scoreNormalised(const std::string& d, const std::string& t) {
    if (d.empty() || t.empty()) return 0;
    if (d == t) return 3;
    if (d.size() >= 2 && t.compare(0, d.size(), d) == 0) return 2;
    if (d.size() < 3 || d[0] != t[0] || d.size() > t.size()) return 0;
    size_t k = 0;
    for (char c : t)
        if (k < d.size() && c == d[k]) ++k;
    return k == d.size() ? 1 : 0;
}

} // namespace

// ---- unit ---------------------------------------------------------------------

Unit::Unit(bool extender, uint32_t serial) : extender_(extender) {
    // Seven ASCII digits, different per unit, so the DAW can tell the units apart.
    for (int i = 6; i >= 0; --i) {
        serial_[(size_t)i] = (uint8_t)('0' + serial % 10);
        serial /= 10;
    }
    display_.fill(' ');
}

void Unit::reset() {
    const bool had = online_ || std::any_of(mute_.begin(), mute_.end(), [](bool b) { return b; }) ||
                     std::any_of(solo_.begin(), solo_.end(), [](bool b) { return b; });
    display_.fill(' ');
    mute_.fill(false);
    solo_.fill(false);
    online_ = false;
    if (had) ++revision_;
}

Strip Unit::strip(int index) const {
    Strip s;
    if (index < 0 || index >= kStrips) return s;
    s.name = trimmed(display_.data() + index * kNameChars, kNameChars);
    s.mute = mute_[(size_t)index];
    s.solo = solo_[(size_t)index];
    return s;
}

std::vector<uint8_t> Unit::reply(uint8_t command, const std::vector<uint8_t>& payload) const {
    std::vector<uint8_t> r{0xf0, 0x00, 0x00, 0x66, extender_ ? kModelExtender : kModelMain, command};
    r.insert(r.end(), payload.begin(), payload.end());
    r.push_back(0xf7);
    return r;
}

std::vector<uint8_t> Unit::handle(const uint8_t* data, size_t size) {
    if (data == nullptr || size == 0) return {};
    if (data[0] == 0xf0) {
        // F0 00 00 66 <model> <command> ... F7
        if (size < 7 || data[size - 1] != 0xf7 || data[1] != 0x00 || data[2] != 0x00 || data[3] != 0x66) return {};
        if (data[4] != kModelMain && data[4] != kModelExtender) return {};
        return sysex(data + 5, size - 6);
    }
    const uint8_t status = data[0] & 0xf0;
    if ((status != 0x90 && status != 0x80) || size < 3) return {};
    const int note = data[1] & 0x7f;
    const bool on = status == 0x90 && (data[2] & 0x7f) != 0; // 7F on, 01 blinking, 00 off
    bool* led = nullptr;
    if (note >= kSoloNote && note < kSoloNote + kStrips) led = &solo_[(size_t)(note - kSoloNote)];
    else if (note >= kMuteNote && note < kMuteNote + kStrips) led = &mute_[(size_t)(note - kMuteNote)];
    if (led == nullptr) return {};
    online_ = true;
    if (*led != on) {
        *led = on;
        ++revision_;
    }
    return {};
}

std::vector<uint8_t> Unit::sysex(const uint8_t* body, size_t size) {
    if (size == 0) return {};
    switch (body[0]) {
    case kDeviceQuery: {
        // Answer with serial number and a challenge. The DAW's response to the challenge
        // is not checked: Raumklang accepts any host.
        online_ = true;
        std::vector<uint8_t> p(serial_.begin(), serial_.end());
        p.insert(p.end(), {0x01, 0x02, 0x03, 0x04});
        return reply(kHostConnectionQuery, p);
    }
    case kHostConnectionReply:
        online_ = true;
        return reply(kConnectionConfirm, std::vector<uint8_t>(serial_.begin(), serial_.end()));
    case kVersionRequest:
        return reply(kVersionReply, {'V', '1', '.', '0', '2'});
    case kGoOffline:
    case kReset:
        reset();
        return {};
    case kAllLedsOff:
        if (std::any_of(mute_.begin(), mute_.end(), [](bool b) { return b; }) || std::any_of(solo_.begin(), solo_.end(), [](bool b) { return b; }))
            ++revision_;
        mute_.fill(false);
        solo_.fill(false);
        return {};
    case kDisplay: {
        if (size < 2) return {};
        const int offset = body[1];
        if (offset >= kDisplayChars) return {};
        online_ = true;
        bool changed = false;
        for (size_t i = 2; i < size && offset + (int)(i - 2) < kDisplayChars; ++i) {
            const char c = (char)(body[i] & 0x7f);
            char& slot = display_[(size_t)(offset + (int)(i - 2))];
            if (slot != c) {
                slot = c;
                changed = changed || offset + (int)(i - 2) < kDisplayChars / 2; // only the upper row holds names
            }
        }
        if (changed) ++revision_;
        return {};
    }
    default:
        return {};
    }
}

// ---- matching -------------------------------------------------------------------

int matchScore(const std::string& displayName, const std::string& trackName) {
    const std::string d = normalise(displayName, false);
    return std::max(scoreNormalised(d, normalise(trackName, false)), scoreNormalised(d, normalise(trackName, true)));
}

std::vector<TrackState> resolve(const std::vector<Strip>& strips, const std::vector<std::string>& trackNames) {
    const size_t nt = trackNames.size(), ns = strips.size();
    std::vector<TrackState> out(nt);
    if (nt == 0 || ns == 0) return out;
    std::vector<int> score(nt * ns, 0);
    for (size_t t = 0; t < nt; ++t)
        for (size_t s = 0; s < ns; ++s)
            if (!strips[s].name.empty()) score[t * ns + s] = matchScore(strips[s].name, trackNames[t]);

    std::vector<bool> trackDone(nt, false), stripUsed(ns, false);
    // Best fits first; a channel taken at a better level is gone for the weaker ones.
    for (int level = 3; level >= 1; --level) {
        std::vector<std::vector<size_t>> cand(nt);
        std::vector<int> claims(ns, 0);
        for (size_t t = 0; t < nt; ++t) {
            if (trackDone[t]) continue;
            for (size_t s = 0; s < ns; ++s)
                if (!stripUsed[s] && score[t * ns + s] == level) cand[t].push_back(s);
            for (size_t s : cand[t]) ++claims[s];
        }
        std::vector<size_t> taken;
        for (size_t t = 0; t < nt; ++t) {
            if (cand[t].empty()) continue;
            trackDone[t] = true;
            if (cand[t].size() == 1 && claims[cand[t][0]] == 1) {
                const Strip& s = strips[cand[t][0]];
                out[t] = {true, s.mute, s.solo};
                taken.push_back(cand[t][0]);
                continue;
            }
            // Same name on several channels: only certain if they all agree.
            const Strip& first = strips[cand[t][0]];
            const bool agree = std::all_of(cand[t].begin(), cand[t].end(), [&](size_t s) {
                return strips[s].mute == first.mute && strips[s].solo == first.solo;
            });
            if (agree) out[t] = {true, first.mute, first.solo};
            taken.insert(taken.end(), cand[t].begin(), cand[t].end());
        }
        for (size_t s : taken) stripUsed[s] = true;
    }
    return out;
}

} // namespace rk::mackie
