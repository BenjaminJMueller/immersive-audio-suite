#include "DawControl.h"

DawControl::~DawControl() { stop(); }

bool DawControl::start() {
#if JUCE_MAC || JUCE_LINUX
    if (!ports_.empty()) return true;
    std::vector<std::unique_ptr<Port>> ports;
    for (int i = 0; i < kUnits; ++i) {
        // The first unit is the Mackie Control, the others its extenders (XT).
        auto p = std::make_unique<Port>(Port{nullptr, nullptr, rk::mackie::Unit(i > 0, (uint32_t)(5243100 + i))});
        const juce::String name = "Raumklang " + juce::String(i + 1);
        p->out = juce::MidiOutput::createNewDevice(name);
        if (p->out == nullptr) break;
        ports.push_back(std::move(p));
    }
    if (ports.empty()) return false;
    {
        const std::lock_guard<std::mutex> g(lock_);
        ports_ = std::move(ports);
    }
    // Inputs last: from here on the DAW can talk to us, and every port has its output already.
    for (int i = 0; i < (int)ports_.size(); ++i) {
        auto in = juce::MidiInput::createNewDevice("Raumklang " + juce::String(i + 1), this);
        if (in == nullptr) continue;
        in->start();
        const std::lock_guard<std::mutex> g(lock_);
        ports_[(size_t)i]->in = std::move(in);
    }
    return true;
#else
    return false;
#endif
}

void DawControl::stop() {
    std::vector<std::unique_ptr<Port>> ports;
    for (auto& p : ports_)
        if (p->in != nullptr) p->in->stop(); // no more callbacks after this
    {
        const std::lock_guard<std::mutex> g(lock_);
        ports.swap(ports_);
    }
}

int DawControl::connectedUnits() const {
    const std::lock_guard<std::mutex> g(lock_);
    int n = 0;
    for (const auto& p : ports_) n += p->unit.online() ? 1 : 0;
    return n;
}

uint32_t DawControl::revision() const {
    const std::lock_guard<std::mutex> g(lock_);
    uint32_t r = 0;
    for (const auto& p : ports_) r += p->unit.revision();
    return r;
}

std::vector<rk::mackie::TrackState> DawControl::resolve(const std::vector<std::string>& trackNames) const {
    std::vector<rk::mackie::Strip> strips;
    {
        const std::lock_guard<std::mutex> g(lock_);
        for (const auto& p : ports_)
            for (int s = 0; s < rk::mackie::kStrips; ++s) strips.push_back(p->unit.strip(s));
    }
    return rk::mackie::resolve(strips, trackNames);
}

void DawControl::handleIncomingMidiMessage(juce::MidiInput* source, const juce::MidiMessage& message) {
    std::vector<uint8_t> answer;
    juce::MidiOutput* out = nullptr;
    {
        const std::lock_guard<std::mutex> g(lock_);
        for (auto& p : ports_) {
            if (p->in.get() != source) continue;
            answer = p->unit.handle(message.getRawData(), (size_t)juce::jmax(0, message.getRawDataSize()));
            out = p->out.get();
            break;
        }
    }
    if (out != nullptr && !answer.empty()) out->sendMessageNow(juce::MidiMessage(answer.data(), (int)answer.size()));
}
