#include "state.h"

// ----------------------------------------------------------------------------
//  Window layout & Metrics (Original UI: 1100x700)
// ----------------------------------------------------------------------------
int winW           = 1100;
int winH           = 700;
int canvasW        = winW - PANEL_W;     // 970
int canvasH        = winH - STATUS_H;    // 676

// ----------------------------------------------------------------------------
//  Original 16-colour Palette
// ----------------------------------------------------------------------------
const Color palette[PALETTE_SIZE] = {
    {0, 0, 0},       {255, 255, 255}, {128, 128, 128}, {64, 64, 64},
    {255, 0, 0},     {128, 0, 0},     {255, 128, 0},   {255, 255, 0},
    {0, 200, 0},     {0, 100, 0},     {0, 255, 255},   {0, 0, 255},
    {0, 0, 128},     {128, 0, 255},   {255, 0, 255},   {139, 69, 19}
};

const char* toolNames[TOOL_COUNT] = {
    "Pencil", "Line", "Rectangle", "Circle", "Ellipse", "Flood Fill", "Boundary Fill", "Eraser"
};

// ----------------------------------------------------------------------------
//  Global Application State
// ----------------------------------------------------------------------------
std::vector<unsigned char> canvas(canvasW * canvasH * 3, 255);
std::vector<Shape> shapeList;
int nextShapeId = 1;

std::vector<CanvasSnapshot> undoStack;
const size_t MAX_UNDO = 20;

Tool  currentTool    = PENCIL;
Color drawColor      = BLACK;
Color boundaryColor  = BLACK;
int   brushSize      = 1;
bool  eightConnected = false;

// Active / Transformable Shape state
bool  hasActiveShape = false;
Shape activeShape;
HandleType activeHandle = HANDLE_NONE;
int   dragLastCanvasX = 0;
int   dragLastCanvasY = 0;

// Mouse dragging state
bool dragging = false;
int  startX = 0, startY = 0;
int  curX = 0, curY = 0;
int  lastX = 0, lastY = 0;
int  mouseX = -1, mouseY = -1;

// Drawing rasterization settings
Color activeColor = BLACK;
int   activeSize  = 1;
bool  previewMode = false;

std::string statusMessage = "Welcome to Mini Paint!";

std::vector<Button> buttons;
int hoverButton = -1;
