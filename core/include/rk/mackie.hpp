// Raumklang core: Mackie Control, the side of a control surface.
//
// A DAW never tells a plugin whether its track is muted or soloed: neither AU nor VST3
// carries that state, and in Logic Pro the mute of a channel strip acts behind the
// plugins. What every common DAW does send is the state of its mute and solo buttons to
// a control surface. Raumklang therefore presents itself to the DAW as a Mackie Control
// (and as extenders, eight channels each) and reads three things from what the DAW sends:
// the channel names in the upper display row, the mute LEDs and the solo LEDs.
//
// This file holds only the protocol, without MIDI ports, so it can be tested anywhere.
// Everything the DAW sends is treated as untrusted: sizes and offsets are checked.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace rk::mackie {

inline constexpr int kStrips = 8;       // channels per unit
inline constexpr int kNameChars = 7;    // display characters per channel and row
inline constexpr int kDisplayChars = 112; // two rows of 56

/// What a unit knows about one of its channels.
struct Strip {
    std::string name; // upper display row, trimmed; empty if the DAW shows nothing there
    bool mute = false;
    bool solo = false;
};

/// One emulated unit: a Mackie Control or a Mackie Control XT (extender).
class Unit {
public:
    explicit Unit(bool extender = false, uint32_t serial = 1);

    /// Feeds one complete MIDI message from the DAW (a SysEx message including F0 and F7,
    /// or a short message). Returns the bytes to send back, empty if there is no answer.
    std::vector<uint8_t> handle(const uint8_t* data, size_t size);

    Strip strip(int index) const;
    /// True once the DAW has talked to this unit (handshake, display or LEDs).
    bool online() const noexcept { return online_; }
    /// Counts every change of a name, mute or solo, so callers can skip unchanged states.
    uint32_t revision() const noexcept { return revision_; }
    /// Forgets everything, e.g. when the DAW goes offline.
    void reset();

private:
    std::vector<uint8_t> sysex(const uint8_t* body, size_t size); // without F0 header and F7
    std::vector<uint8_t> reply(uint8_t command, const std::vector<uint8_t>& payload) const;

    bool extender_;
    std::array<uint8_t, 7> serial_{};
    std::array<char, kDisplayChars> display_{};
    std::array<bool, kStrips> mute_{};
    std::array<bool, kStrips> solo_{};
    bool online_ = false;
    uint32_t revision_ = 0;
};

/// How well a display name (as the DAW shortens it) fits a track name:
/// 3 = the same, 2 = the track name starts with it, 1 = its letters appear in the track
/// name in the same order, starting with the same letter (vowels and spaces left out), 0 = no fit.
int matchScore(const std::string& displayName, const std::string& trackName);

/// The DAW's mute and solo for one track, if its channel could be found.
struct TrackState {
    bool known = false;
    bool mute = false;
    bool solo = false;
};

/// Finds the channel of every track name among the strips of all units and returns their
/// states, in the order of `trackNames`. A channel counts for one track only; tracks with the
/// same name share the state if all their candidate channels agree, otherwise stay unknown.
std::vector<TrackState> resolve(const std::vector<Strip>& strips, const std::vector<std::string>& trackNames);

} // namespace rk::mackie
