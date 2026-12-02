// "Raumklang Quelle": put one on every track. It places the track's audio in the
// room and outputs one channel per speaker (set the track to as many channels as
// the speaker setup has), or sends it to the Raumklang app. The speaker setup comes from
// the app through a file, so every instance always uses the same room.
#pragma once

#include <array>
#include <map>

#include <juce_audio_processors/juce_audio_processors.h>
#include <rk/bridge.hpp>
#include <rk/engine.hpp>
#include <rk_ui/Scene.h>

namespace rkplug {

class SourceProcessor : public juce::AudioProcessor, private juce::Timer {
public:
    SourceProcessor();
    ~SourceProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Raumklang Quelle"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 6.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock& dest) override;
    void setStateInformation(const void* data, int size) override;
    void updateTrackProperties(const TrackProperties& properties) override;

    /// Where the audio goes: 0 automatic (app if it runs), 1 always the app, 2 the DAW track.
    enum class Route { Automatic = 0, App = 1, Daw = 2 };
    /// What the editor shows about the connection (message thread).
    struct LinkStatus {
        bool sending = false;          // audio currently goes to the app
        bool appRunning = false;
        bool rateMismatch = false;     // app runs at another sample rate
        bool bridgeAvailable = false;  // shared memory could be opened
        int slot = -1;
        double appSampleRate = 0.0;
        double sampleRate = 0.0;
        Route route = Route::Automatic;
    };
    LinkStatus linkStatus() const;
    /// Name shown in the app: the own name if set, else the DAW track's name.
    juce::String displayName() const;
    juce::String customName() const;
    juce::String dawTrackName() const;
    /// Colour of the DAW track, transparent if the host does not tell.
    juce::Colour dawTrackColour() const;
    /// Message thread. Empty: follow the DAW track's name again.
    void setCustomName(const juce::String& name);

    juce::AudioProcessorValueTreeState params;
    rk::Engine engine;

    /// Message thread: the room this instance currently renders into.
    rkui::Scene setupSnapshot() const;
    /// Message thread: position of the (mono) source for the stage view.
    rk::Vec3 sourcePosition() const;
    void setSourcePosition(rk::Vec3 p);
    int outputChannels() const { return outputChannels_.load(); }
    float takeOutputPeak(int c) { return engine.takeOutputPeak(c); }
    float takeInputPeak() { return inputPeak_.exchange(0.0f); }

private:
    void timerCallback() override;
    void housekeeping();
    int tick_ = 0;
    // Changes made in the app (position, mix), per parameter id (message thread).
    struct AppGesture {
        bool open = false;
        double lastMs = 0.0;
    };
    std::map<juce::String, AppGesture> appGestures_;
    void applyFromApp(const char* id, float value, double now);
    void endAppGestures(double now, bool all);
    void declickTransportStop(juce::AudioBuffer<float>& buffer, int numIn, int n) noexcept;
    bool wasPlaying_ = false;             // audio thread
    std::array<float, 2> lastIn_{};       // audio thread: last input sample per channel
    void reloadSetup(bool force);
    void applyEngineConfig();

    juce::CriticalSection setupLock_;
    rkui::Scene setup_;
    juce::Time setupFileTime_;
    std::atomic<int> outputChannels_{2};
    std::atomic<float>* az_ = nullptr;
    std::atomic<float>* el_ = nullptr;
    std::atomic<float>* dist_ = nullptr;
    std::atomic<float>* spread_ = nullptr;
    std::atomic<float>* gain_ = nullptr;
    std::atomic<float>* send_ = nullptr;
    std::atomic<float>* subSend_ = nullptr;
    std::atomic<float>* width_ = nullptr;
    std::atomic<float>* distAmt_ = nullptr;
    std::atomic<float>* route_ = nullptr;
    std::atomic<float>* mute_ = nullptr;
    std::atomic<float>* solo_ = nullptr;

    // Plugin -> app bridge (no routing software needed).
    rk::bridge::Sender sender_;
    std::atomic<bool> appRunning_{false};
    std::atomic<bool> appUsable_{false}; // running and at the same sample rate
    std::atomic<bool> sending_{false};
    std::atomic<float> inputPeak_{0.0f};
    std::atomic<double> appSampleRate_{0.0};
    juce::CriticalSection nameLock_;
    juce::String trackName_;
    juce::Colour trackColour_;
    juce::String customName_;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SourceProcessor)
};

} // namespace rkplug
