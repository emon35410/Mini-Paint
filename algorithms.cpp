#include "algorithms.h"
#include "canvas.h"
#include "state.h"

// ============================================================================
//  ALGORITHM 1 : BRESENHAM'S LINE DRAWING ALGORITHM
//  Works for all octants using only integer addition/subtraction.
// ============================================================================
void bresenhamLine(int x0, int y0, int x1, int y1) {
    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;     // step direction in x
    int sy = (y0 < y1) ? 1 : -1;     // step direction in y
    int err = dx - dy;               // decision parameter

    while (true) {
        plot(x0, y0);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x0 += sx; }   // move horizontally
        if (e2 <  dx) { err += dx; y0 += sy; }   // move vertically
    }
}

// Rectangle = 4 Bresenham lines between opposite corners (x0,y0) and (x1,y1)
void drawRectangle(int x0, int y0, int x1, int y1) {
    bresenhamLine(x0, y0, x1, y0);
    bresenhamLine(x1, y0, x1, y1);
    bresenhamLine(x1, y1, x0, y1);
    bresenhamLine(x0, y1, x0, y0);
}

// ============================================================================
//  ALGORITHM 2 : MIDPOINT CIRCLE ALGORITHM
//  Computes points of one octant (x from 0 to x == y) and mirrors them to the
//  other 7 octants using 8-way symmetry.
// ============================================================================
static void plotCirclePoints(int xc, int yc, int x, int y) {
    plot(xc + x, yc + y); plot(xc - x, yc + y);
    plot(xc + x, yc - y); plot(xc - x, yc - y);
    plot(xc + y, yc + x); plot(xc - y, yc + x);
    plot(xc + y, yc - x); plot(xc - y, yc - x);
}

void midpointCircle(int xc, int yc, int r) {
    int x = 0, y = r;
    int p = 1 - r;                   // initial decision parameter
    plotCirclePoints(xc, yc, x, y);
    while (x < y) {
        x++;
        if (p < 0) {
            p += 2 * x + 1;
        } else {
            y--;
            p += 2 * (x - y) + 1;
        }
        plotCirclePoints(xc, yc, x, y);
    }
}

// ============================================================================
//  ALGORITHM 3 : MIDPOINT ELLIPSE ALGORITHM
//  Region 1 : slope magnitude < 1  -> step in x each iteration
//  Region 2 : slope magnitude >= 1 -> step in y each iteration
// ============================================================================
static void plotEllipsePoints(int xc, int yc, int x, int y) {
    plot(xc + x, yc + y); plot(xc - x, yc + y);
    plot(xc + x, yc - y); plot(xc - x, yc - y);
}

void midpointEllipse(int xc, int yc, int rx, int ry) {
    if (rx == 0 || ry == 0) {        // degenerate ellipse -> a line
        bresenhamLine(xc - rx, yc - ry, xc + rx, yc + ry);
        return;
    }
    double rx2 = (double)rx * rx;
    double ry2 = (double)ry * ry;
    int x = 0, y = ry;
    double px = 0;                   // 2 * ry^2 * x
    double py = 2 * rx2 * y;         // 2 * rx^2 * y

    // ---- Region 1 ----
    double p1 = ry2 - rx2 * ry + 0.25 * rx2;
    while (px < py) {
        plotEllipsePoints(xc, yc, x, y);
        x++;
        px += 2 * ry2;
        if (p1 < 0) {
            p1 += ry2 + px;
        } else {
            y--;
            py -= 2 * rx2;
            p1 += ry2 + px - py;
        }
    }

    // ---- Region 2 ----
    double p2 = ry2 * (x + 0.5) * (x + 0.5) + rx2 * (y - 1) * (y - 1) - rx2 * ry2;
    while (y >= 0) {
        plotEllipsePoints(xc, yc, x, y);
        y--;
        py -= 2 * rx2;
        if (p2 > 0) {
            p2 += rx2 - py;
        } else {
            x++;
            px += 2 * ry2;
            p2 += rx2 - py + px;
        }
    }
}

// ============================================================================
//  ALGORITHM 4 : FLOOD FILL
// ============================================================================
static void pushNeighbours(std::vector< std::pair<int, int> >& st, int x, int y) {
    st.push_back(std::make_pair(x + 1, y));
    st.push_back(std::make_pair(x - 1, y));
    st.push_back(std::make_pair(x, y + 1));
    st.push_back(std::make_pair(x, y - 1));
    if (eightConnected) {            // diagonal neighbours
        st.push_back(std::make_pair(x + 1, y + 1));
        st.push_back(std::make_pair(x - 1, y + 1));
        st.push_back(std::make_pair(x + 1, y - 1));
        st.push_back(std::make_pair(x - 1, y - 1));
    }
}

void floodFill(int sx, int sy, Color fill) {
    if (!inCanvas(sx, sy)) return;
    Color target = getPixel(sx, sy);
    if (target == fill) return;      // nothing to do

    std::vector< std::pair<int, int> > st;
    st.push_back(std::make_pair(sx, sy));
    while (!st.empty()) {
        int x = st.back().first, y = st.back().second;
        st.pop_back();
        if (!inCanvas(x, y) || getPixel(x, y) != target) continue;
        writePixel(x, y, fill);
        pushNeighbours(st, x, y);
    }
}

// ============================================================================
//  ALGORITHM 5 : BOUNDARY FILL
// ============================================================================
void boundaryFill(int sx, int sy, Color fill, Color boundary) {
    if (!inCanvas(sx, sy)) return;
    Color c = getPixel(sx, sy);
    if (c == boundary || c == fill) return;

    std::vector< std::pair<int, int> > st;
    st.push_back(std::make_pair(sx, sy));
    while (!st.empty()) {
        int x = st.back().first, y = st.back().second;
        st.pop_back();
        if (!inCanvas(x, y)) continue;
        c = getPixel(x, y);
        if (c == boundary || c == fill) continue;
        writePixel(x, y, fill);
        pushNeighbours(st, x, y);
    }
}
