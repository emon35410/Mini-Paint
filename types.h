#pragma once

#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/glut.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cctype>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>

// ----------------------------------------------------------------------------
//  Window layout & Metrics
// ----------------------------------------------------------------------------
extern int winW;
extern int winH;
const int PANEL_W  = 156;                 // left tool panel
const int STATUS_H = 26;                  // bottom status bar
const int CANVAS_X = PANEL_W;             // canvas position inside the window
const int CANVAS_Y = STATUS_H;
extern int canvasW;
extern int canvasH;

// ----------------------------------------------------------------------------
//  Colour type & Original 16-color Palette
// ----------------------------------------------------------------------------
struct Color {
    unsigned char r, g, b;
};

inline bool operator==(const Color& a, const Color& b) {
    return a.r == b.r && a.g == b.g && a.b == b.b;
}
inline bool operator!=(const Color& a, const Color& b) {
    return !(a == b);
}

const Color WHITE = {255, 255, 255};
const Color BLACK = {0, 0, 0};

const int PALETTE_SIZE = 16;
extern const Color palette[PALETTE_SIZE];

// Palette swatch geometry (4x4 grid aligned with 136px controls)
const int SWATCH_W = 31, SWATCH_H = 22, SWATCH_GAP = 4;
inline int getPaletteTop() {
    return winH - 488;
}

// ----------------------------------------------------------------------------
//  Tools & Shape Definitions (Original Tools)
// ----------------------------------------------------------------------------
enum Tool {
    PENCIL,
    LINE,
    RECTANGLE,
    CIRCLE,
    ELLIPSE,
    FLOOD_FILL,
    BOUNDARY_FILL,
    ERASER,
    TOOL_COUNT
};

extern const char* toolNames[TOOL_COUNT];

enum HandleType {
    HANDLE_NONE = -1,
    HANDLE_NW = 0,
    HANDLE_N,
    HANDLE_NE,
    HANDLE_E,
    HANDLE_SE,
    HANDLE_S,
    HANDLE_SW,
    HANDLE_W,
    HANDLE_MOVE
};

struct Shape {
    int id;
    Tool type;
    int x0, y0, x1, y1;
    Color color;
    int thickness;
};

// ----------------------------------------------------------------------------
//  Tool panel buttons (Original Buttons)
// ----------------------------------------------------------------------------
enum ButtonId {
    BTN_TOOL_FIRST = 0,                       // 0..7 are the tools
    BTN_UNDO = TOOL_COUNT,
    BTN_CLEAR,
    BTN_SAVE,
    BTN_SIZE_DOWN,
    BTN_SIZE_UP,
    BTN_CONNECTIVITY
};

struct Button {
    int x, y, w, h;          // bottom-left corner + size (window coords, y up)
    std::string label;
    int id;
    bool contains(int px, int py) const {
        return px >= x && px <= x + w && py >= y && py <= y + h;
    }
};

// Undo history snapshot
struct CanvasSnapshot {
    std::vector<unsigned char> pixels;
    int w, h;
    std::vector<Shape> shapes;
    bool hadActiveShape;
    Shape activeShp;
};
