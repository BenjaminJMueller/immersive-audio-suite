// The main window's frame: size and position that fit the screen, and on Windows a
// title bar in the colours of the app.
#pragma once

namespace juce { class Component; class DocumentWindow; }

namespace rkapp {

/// Keeps the whole window, title bar and its buttons included, inside the work area of the
/// screen it is on (without the taskbar or the menu bar). Shrinks it if it is too large,
/// e.g. on a notebook with 125 or 150 percent display scaling.
void fitOnScreen(juce::DocumentWindow& window);

/// Windows 10 and 11: dark or light title bar to match the app, on Windows 11 also in the
/// colour of the app's top bar. Call after the window is visible and after a theme change.
/// No effect on other systems.
void styleTitleBar(juce::Component& window);

} // namespace rkapp
