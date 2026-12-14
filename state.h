#pragma once

#include "types.h"

// ----------------------------------------------------------------------------
//  Global Application State Declarations
// ----------------------------------------------------------------------------
extern std::vector<unsigned char> canvas;
extern std::vector<Shape> shapeList;
extern int nextShapeId;

extern std::vector<CanvasSnapshot> undoStack;
extern const size_t MAX_UNDO;

extern Tool  currentTool;
extern Color drawColor;
extern Color boundaryColor;
extern int   brushSize;
extern bool  eightConnected;

// Active / Transformable Shape state (Enables moving & resizing drawn shapes)
extern bool  hasActiveShape;
extern Shape activeShape;
extern HandleType activeHandle;
extern int   dragLastCanvasX;
extern int   dragLastCanvasY;

// Mouse dragging state (canvas coordinates)
extern bool dragging;
extern int  startX, startY;      // where the drag started (shapes)
extern int  curX, curY;          // current drag position (shapes)
extern int  lastX, lastY;        // previous point (pencil / eraser)
extern int  mouseX, mouseY;      // for status bar

// Settings used by plot() while a shape is being rasterised
extern Color activeColor;
extern int   activeSize;
extern bool  previewMode;        // true -> plot() draws to screen only (rubber band)

extern std::string statusMessage;

extern std::vector<Button> buttons;
extern int hoverButton;
