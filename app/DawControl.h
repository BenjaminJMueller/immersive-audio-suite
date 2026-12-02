#pragma once

#include <rk/mackie.hpp>

#include <juce_audio_devices/juce_audio_devices.h>

#include <memory>
#include <mutex>
#include <string>
#include <vector>

/// Reads mute and solo of the DAW's own tracks. No plugin format carries them, so Raumklang
/// offers itself to the DAW as a Mackie Control with extenders (virtual MIDI ports
/// "Raumklang 1" to "Raumklang 4", eight channels each) and follows the names, mute LEDs and
/// solo LEDs the DAW sends there. Virtual MIDI ports exist on macOS and Linux; on Windows the
/// class stays inactive.
class DawControl : private juce::MidiInputCallback {
public:
    static constexpr int kUnits = 4;

    DawControl() = default;
    ~DawControl() override;

    /// Message thread: creates the virtual ports. Returns false where that is not possible.
    bool start();
    void stop();
    bool active() const noexcept { return !ports_.empty(); }
    /// Number of units the DAW talks to (0 while it has not set them up as a control surface).
    int connectedUnits() const;
    /// Any thread: changes with every name, mute or solo the DAW sends.
    uint32_t revision() const;
    /// Mute and solo of the DAW tracks with these names, in the same order.
    std::vector<rk::mackie::TrackState> resolve(const std::vector<std::string>& trackNames) const;

private:
    struct Port {
        std::unique_ptr<juce::MidiInput> in;
        std::unique_ptr<juce::MidiOutput> out;
        rk::mackie::Unit unit;
    };
    void handleIncomingMidiMessage(juce::MidiInput* source, const juce::MidiMessage& message) override;

    mutable std::mutex lock_;
    std::vector<std::unique_ptr<Port>> ports_;
};
