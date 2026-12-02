#include "WindowFrame.h"

#include <juce_gui_basics/juce_gui_basics.h>
#include <rk_ui/Theme.h>

#if JUCE_WINDOWS
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <dwmapi.h>
#endif

namespace rkapp {

void fitOnScreen(juce::DocumentWindow& window) {
    const auto& displays = juce::Desktop::getInstance().getDisplays();
    const auto* display = displays.getDisplayForRect(window.getScreenBounds());
    if (display == nullptr) display = displays.getPrimaryDisplay();
    if (display == nullptr) return;

    // With the native title bar the component is only the client area; the frame
    // (title bar, borders) lies outside of it.
    juce::BorderSize<int> frame(32, 8, 8, 8);
    if (auto* peer = window.getPeer())
        if (const auto f = peer->getFrameSizeIfPresent()) frame = *f;
    const auto area = display->userBounds.toNearestIntEdges().reduced(4);
    const int maxW = juce::jmax(320, area.getWidth() - frame.getLeftAndRight());
    const int maxH = juce::jmax(240, area.getHeight() - frame.getTopAndBottom());

    // The minimum size must never be larger than the screen, or the window cannot shrink to fit.
    window.setResizeLimits(juce::jmin(980, maxW), juce::jmin(600, maxH), 10000, 10000);
    if (window.isFullScreen() || window.isMinimised()) return;

    auto b = window.getBounds(); // client area in screen coordinates
    b.setSize(juce::jmin(b.getWidth(), maxW), juce::jmin(b.getHeight(), maxH));
    // Frame included, the window must lie inside the work area: the title bar with its buttons on top.
    const auto inner = juce::Rectangle<int>(area.getX() + frame.getLeft(), area.getY() + frame.getTop(), maxW, maxH);
    b = b.constrainedWithin(inner);
    if (b != window.getBounds()) window.setBounds(b);
}

void styleTitleBar(juce::Component& window) {
#if JUCE_WINDOWS
    auto* peer = window.getPeer();
    if (peer == nullptr) return;
    auto hwnd = (HWND)peer->getNativeHandle();
    if (hwnd == nullptr) return;
    const auto& p = rkui::palette();
    // Each attribute is simply ignored where Windows does not know it.
    const BOOL dark = rkui::isDark() ? TRUE : FALSE;
    constexpr DWORD kImmersiveDarkMode = 20, kImmersiveDarkModeOld = 19, kCaptionColour = 35, kTextColour = 36, kBorderColour = 34;
    if (FAILED(DwmSetWindowAttribute(hwnd, kImmersiveDarkMode, &dark, sizeof(dark))))
        DwmSetWindowAttribute(hwnd, kImmersiveDarkModeOld, &dark, sizeof(dark));
    const auto ref = [](juce::Colour c) { return (COLORREF)RGB(c.getRed(), c.getGreen(), c.getBlue()); };
    const COLORREF caption = ref(p.bar), text = ref(p.text), border = ref(p.lineStrong.overlaidWith(p.bar));
    DwmSetWindowAttribute(hwnd, kCaptionColour, &caption, sizeof(caption));
    DwmSetWindowAttribute(hwnd, kTextColour, &text, sizeof(text));
    DwmSetWindowAttribute(hwnd, kBorderColour, &border, sizeof(border));
    // Windows 10 repaints the frame only when it is told to.
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
#else
    juce::ignoreUnused(window);
#endif
}

} // namespace rkapp
