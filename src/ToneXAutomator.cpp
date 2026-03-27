#include <JuceHeader.h>
#include "ToneXAutomator.h"

// ─────────────────────────────────────────────────────────────────────────────
// Windows implementation
// ─────────────────────────────────────────────────────────────────────────────
#if defined(_WIN32)

static BOOL CALLBACK enumWindowsProc(HWND hwnd, LPARAM lParam)
{
    char title[256] = {};
    GetWindowTextA(hwnd, title, sizeof(title));

    if (IsWindowVisible(hwnd) && strstr(title, "ToneX") != nullptr)
    {
        *reinterpret_cast<HWND*>(lParam) = hwnd;
        return FALSE; // stop enumeration
    }
    return TRUE;
}

bool ToneXAutomator::findToneXWindow()
{
    toneXWindow = nullptr;
    EnumWindows(enumWindowsProc, reinterpret_cast<LPARAM>(&toneXWindow));
    return toneXWindow != nullptr;
}

static void simulateClick(int screenX, int screenY)
{
    INPUT inputs[2] = {};

    // Move
    inputs[0].type           = INPUT_MOUSE;
    inputs[0].mi.dwFlags     = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;
    inputs[0].mi.dx           = static_cast<LONG>((screenX * 65536) / GetSystemMetrics(SM_CXSCREEN));
    inputs[0].mi.dy           = static_cast<LONG>((screenY * 65536) / GetSystemMetrics(SM_CYSCREEN));

    // Click down + up
    INPUT clickDown = {};
    clickDown.type       = INPUT_MOUSE;
    clickDown.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;

    INPUT clickUp = {};
    clickUp.type       = INPUT_MOUSE;
    clickUp.mi.dwFlags = MOUSEEVENTF_LEFTUP;

    SendInput(1, &inputs[0], sizeof(INPUT));
    SendInput(1, &clickDown, sizeof(INPUT));
    SendInput(1, &clickUp,   sizeof(INPUT));
}

bool ToneXAutomator::clickCaptureButton()
{
    if (toneXWindow == nullptr)
        return false;

    RECT rect{};
    if (!GetWindowRect(toneXWindow, &rect))
        return false;

    // Phase 3: derive exact button coordinates by inspecting the ToneX layout.
    // For now we click a placeholder centre position.
    int x = rect.left + (rect.right  - rect.left) / 2;
    int y = rect.top  + (rect.bottom - rect.top)  / 2;

    simulateClick(x, y);
    return true;
}

bool ToneXAutomator::clickTrainButton()
{
    if (toneXWindow == nullptr)
        return false;

    RECT rect{};
    if (!GetWindowRect(toneXWindow, &rect))
        return false;

    // Phase 3: replace with the actual Train button offset.
    int x = rect.left + (rect.right  - rect.left) / 2;
    int y = rect.top  + (rect.bottom - rect.top)  / 2 + 60;

    simulateClick(x, y);
    return true;
}

// ─────────────────────────────────────────────────────────────────────────────
// macOS implementation
// ─────────────────────────────────────────────────────────────────────────────
#elif defined(__APPLE__)

bool ToneXAutomator::findToneXWindow()
{
    toneXWindow = nullptr;

    CFArrayRef windowList = CGWindowListCopyWindowInfo(
        kCGWindowListOptionOnScreenOnly | kCGWindowListExcludeDesktopElements,
        kCGNullWindowID);

    if (windowList == nullptr)
        return false;

    const CFIndex count = CFArrayGetCount(windowList);
    for (CFIndex i = 0; i < count; ++i)
    {
        auto* info = static_cast<CFDictionaryRef>(CFArrayGetValueAtIndex(windowList, i));

        auto* ownerName = static_cast<CFStringRef>(
            CFDictionaryGetValue(info, kCGWindowOwnerName));

        if (ownerName != nullptr)
        {
            char buf[256] = {};
            CFStringGetCString(ownerName, buf, sizeof(buf), kCFStringEncodingUTF8);

            if (strstr(buf, "ToneX") != nullptr)
            {
                // Store the CGWindowID (a uint32_t) as a void* for portability
                auto* numRef = static_cast<CFNumberRef>(
                    CFDictionaryGetValue(info, kCGWindowNumber));
                CGWindowID wid = 0;
                if (numRef != nullptr)
                    CFNumberGetValue(numRef, kCFNumberSInt32Type, &wid);

                toneXWindow = reinterpret_cast<void*>(static_cast<uintptr_t>(wid));
                break;
            }
        }
    }

    CFRelease(windowList);
    return toneXWindow != nullptr;
}

static void simulateClick(CGFloat x, CGFloat y)
{
    CGPoint point = CGPointMake(x, y);

    CGEventRef mouseDown = CGEventCreateMouseEvent(
        nullptr, kCGEventLeftMouseDown, point, kCGMouseButtonLeft);
    CGEventRef mouseUp = CGEventCreateMouseEvent(
        nullptr, kCGEventLeftMouseUp, point, kCGMouseButtonLeft);

    CGEventPost(kCGHIDEventTap, mouseDown);
    CGEventPost(kCGHIDEventTap, mouseUp);

    CFRelease(mouseDown);
    CFRelease(mouseUp);
}

bool ToneXAutomator::clickCaptureButton()
{
    if (toneXWindow == nullptr)
        return false;

    // Phase 3: query the window bounds and compute the Capture button position.
    // Placeholder: click screen centre.
    CGRect displayBounds = CGDisplayBounds(CGMainDisplayID());
    simulateClick(CGRectGetMidX(displayBounds), CGRectGetMidY(displayBounds));
    return true;
}

bool ToneXAutomator::clickTrainButton()
{
    if (toneXWindow == nullptr)
        return false;

    CGRect displayBounds = CGDisplayBounds(CGMainDisplayID());
    simulateClick(CGRectGetMidX(displayBounds), CGRectGetMidY(displayBounds) + 60.0);
    return true;
}

// ─────────────────────────────────────────────────────────────────────────────
// Unsupported platform stub
// ─────────────────────────────────────────────────────────────────────────────
#else

bool ToneXAutomator::findToneXWindow()   { return false; }
bool ToneXAutomator::clickCaptureButton(){ return false; }
bool ToneXAutomator::clickTrainButton()  { return false; }

#endif

// ─────────────────────────────────────────────────────────────────────────────
// Platform-independent orchestration
// ─────────────────────────────────────────────────────────────────────────────

bool ToneXAutomator::startCapture()
{
    if (!findToneXWindow())
    {
        DBG("ToneXAutomator: ToneX window not found.");
        return false;
    }

    if (!clickCaptureButton())
    {
        DBG("ToneXAutomator: failed to click Capture button.");
        return false;
    }

    // Phase 3: wait for the capture audio playback to finish, then train.
    // For now, immediately attempt to click Train.
    if (!clickTrainButton())
    {
        DBG("ToneXAutomator: failed to click Train button.");
        return false;
    }

    return true;
}
