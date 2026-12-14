#pragma once

#include "types.h"
#include "state.h"

// ============================================================================
//  PIXEL-LEVEL OPERATIONS
// ============================================================================
bool inCanvas(int x, int y);
Color getPixel(int x, int y);
void writePixel(int x, int y, Color c);
void setPixel(int x, int y, Color c);
void plot(int x, int y);
void setupBrush();

// ============================================================================
//  SHAPE OPERATIONS (DRAWING & INTERACTIVE MOVING)
// ============================================================================
bool isShapeTool(Tool t);
void drawShape(Tool t, int x0, int y0, int x1, int y1);
void drawShape(const Shape& s);
void getShapeBounds(const Shape& s, int& minX, int& minY, int& maxX, int& maxY);
bool hitTestShape(const Shape& s, int px, int py);
HandleType hitTestHandles(const Shape& s, int px, int py);
void applyHandleDrag(Shape& s, HandleType h, int dx, int dy, int curCanvasX, int curCanvasY);
void commitActiveShape();
void deleteActiveShape();
void rebuildCanvas();

// ============================================================================
//  UNDO / CLEAR / SAVE / RESIZE
// ============================================================================
void pushUndo();
void undo();
void clearCanvas();
void resizeCanvas(int newW, int newH);
bool saveBMP(const char* filename);
void saveCanvas();
