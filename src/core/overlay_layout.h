#pragma once

#include <vector>

namespace nsm {

enum class Edge { Bottom, Top, Left, Right };

struct Rect {
    int left = 0, top = 0, right = 0, bottom = 0;
    int Width() const { return right - left; }
    int Height() const { return bottom - top; }
    bool Empty() const { return Width() <= 0 || Height() <= 0; }
    bool operator==(const Rect&) const = default;
};

struct TaskbarGeometry {
    Rect monitor, taskbar, tray, occupied;  // occupied: other taskbar content (may be empty)
    Edge edge;
    unsigned dpi;
};

// Physical px at geometry.dpi. compactWidth is the text in its compact form ("↑ 15.8MB"), the
// last resort before hiding on a narrow (default-width vertical) or crowded taskbar; 0 = none.
struct OverlaySizes {
    int fullWidth, textOnlyWidth, height;
    int compactWidth = 0;
};

struct OverlayPlacement {
    bool visible = false;
    bool showGraph = false;
    bool compact = false;  // draw the values with FormatSpeedCompact
    Rect rect;
};

OverlayPlacement PlaceOverlay(const TaskbarGeometry& g, const OverlaySizes& s, bool wantGraph);
bool IsTaskbarShown(const Rect& taskbar, const Rect& monitor, Edge edge);
// maximizedWindow: a maximized window with a title bar. With an auto-hidden taskbar it covers
// the whole monitor, but it is an ordinary app, not a fullscreen game or video.
bool IsFullscreenOnMonitor(const Rect& window, const Rect& monitor, bool windowIsShell, bool maximizedWindow = false);
// True if the two rects share some area; touching edges don't count.
bool Overlaps(const Rect& a, const Rect& b);

// A top-level window as FullscreenInFront sees it. The caller lists only windows a person can see
// and use: visible, not minimized or cloaked, and not click-through, no-activate or tool windows
// (overlays drawn over everything, like a GPU driver's, are not apps).
struct StackWindow {
    Rect rect;
    bool topmost = false;
    bool shell = false;                 // the desktop, a taskbar or a shell flyout
    bool maximizedWithCaption = false;  // as in IsFullscreenOnMonitor
};
// Whether a fullscreen app is in front on `monitor`, given the windows in z-order, top first. The
// foreground window alone isn't enough: a game started from a launcher is often drawn on top of
// everything but not activated until it is clicked. Walking down, windows on other monitors, the
// shell and always-on-top windows that don't cover the monitor are passed over; the first
// fullscreen window, or the first ordinary window on the monitor, decides.
bool FullscreenInFront(const std::vector<StackWindow>& topDown, const Rect& monitor);

}  // namespace nsm
