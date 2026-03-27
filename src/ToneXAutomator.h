#pragma once

#include <JuceHeader.h>

#if defined(_WIN32)
  #include <windows.h>
#elif defined(__APPLE__)
  #include <CoreGraphics/CoreGraphics.h>
  #include <CoreFoundation/CoreFoundation.h>
#endif

/** Automates the IK Multimedia ToneX standalone application by locating its
 *  window and simulating the mouse clicks required to trigger a capture/train
 *  session.
 *
 *  Phase 1: stub implementations that locate the window.
 *  Phase 3: full UI-automation sequences. */
class ToneXAutomator
{
public:
    ToneXAutomator()  = default;
    ~ToneXAutomator() = default;

    /** Finds the ToneX standalone application window.
     *  Returns true if the window was found. */
    bool findToneXWindow();

    /** Simulates a mouse click on the Capture button inside ToneX.
     *  findToneXWindow() must have succeeded before calling this. */
    bool clickCaptureButton();

    /** Simulates a mouse click on the Train button inside ToneX. */
    bool clickTrainButton();

    /** Orchestrates the full capture process:
     *  1. findToneXWindow()
     *  2. clickCaptureButton()
     *  3. Waits for capture to complete (Phase 3)
     *  4. clickTrainButton()
     *  Returns true if all steps succeeded. */
    bool startCapture();

private:
#if defined(_WIN32)
    HWND  toneXWindow{ nullptr };
#elif defined(__APPLE__)
    void* toneXWindow{ nullptr }; ///< CGWindowID stored as void* for portability
#else
    void* toneXWindow{ nullptr };
#endif
};
