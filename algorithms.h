#pragma once

#include "types.h"

// ============================================================================
//  COMPUTER GRAPHICS SCAN-CONVERSION & REGION-FILLING ALGORITHMS
// ============================================================================

// Algorithm 1: Bresenham's Line Drawing Algorithm
void bresenhamLine(int x0, int y0, int x1, int y1);

// Rectangle = 4 Bresenham lines
void drawRectangle(int x0, int y0, int x1, int y1);

// Algorithm 2: Midpoint Circle Algorithm (8-way symmetry)
void midpointCircle(int xc, int yc, int r);

// Algorithm 3: Midpoint Ellipse Algorithm (2 regions, 4-way symmetry)
void midpointEllipse(int xc, int yc, int rx, int ry);

// Algorithm 4: Stack-based Flood Fill (4- or 8-connected, non-recursive)
void floodFill(int sx, int sy, Color fill);

// Algorithm 5: Stack-based Boundary Fill (4- or 8-connected, non-recursive)
void boundaryFill(int sx, int sy, Color fill, Color boundary);
