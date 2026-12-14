#include "canvas.h"
#include "algorithms.h"

// ============================================================================
//  PIXEL-LEVEL OPERATIONS
// ============================================================================
bool inCanvas(int x, int y) {
    return x >= 0 && x < canvasW && y >= 0 && y < canvasH;
}

Color getPixel(int x, int y) {
    if (!inCanvas(x, y)) return WHITE;
    int i = (y * canvasW + x) * 3;
    Color c = {canvas[i], canvas[i + 1], canvas[i + 2]};
    return c;
}

void writePixel(int x, int y, Color c) {
    if (!inCanvas(x, y)) return;
    int i = (y * canvasW + x) * 3;
    canvas[i] = c.r; canvas[i + 1] = c.g; canvas[i + 2] = c.b;
}

void setPixel(int x, int y, Color c) {
    if (!inCanvas(x, y)) return;                 // clipping to the canvas
    if (previewMode)
        glVertex2f(x + CANVAS_X + 0.5f, y + CANVAS_Y + 0.5f);
    else
        writePixel(x, y, c);
}

void plot(int x, int y) {
    int half = activeSize / 2;
    for (int dy = -half; dy < activeSize - half; ++dy)
        for (int dx = -half; dx < activeSize - half; ++dx)
            setPixel(x + dx, y + dy, activeColor);
}

void setupBrush() {
    if (currentTool == ERASER) { activeColor = WHITE; activeSize = brushSize * 5; }
    else                       { activeColor = drawColor; activeSize = brushSize; }
}

// ============================================================================
//  SHAPE OPERATIONS & INTERACTIVE MOVING
// ============================================================================
bool isShapeTool(Tool t) {
    return t == LINE || t == RECTANGLE || t == CIRCLE || t == ELLIPSE;
}

void drawShape(Tool t, int x0, int y0, int x1, int y1) {
    switch (t) {
        case LINE:
            bresenhamLine(x0, y0, x1, y1);
            break;
        case RECTANGLE:
            drawRectangle(x0, y0, x1, y1);
            break;
        case CIRCLE: {
            int dx = x1 - x0, dy = y1 - y0;
            int r = (int)std::lround(std::sqrt((double)dx * dx + (double)dy * dy));
            midpointCircle(x0, y0, r);
            break;
        }
        case ELLIPSE: {
            int xc = (x0 + x1) / 2, yc = (y0 + y1) / 2;
            int rx = std::abs(x1 - x0) / 2, ry = std::abs(y1 - y0) / 2;
            midpointEllipse(xc, yc, rx, ry);
            break;
        }
        default:
            break;
    }
}

void drawShape(const Shape& s) {
    activeColor = s.color;
    activeSize  = s.thickness;
    drawShape(s.type, s.x0, s.y0, s.x1, s.y1);
}

void getShapeBounds(const Shape& s, int& minX, int& minY, int& maxX, int& maxY) {
    if (s.type == CIRCLE) {
        int dx = s.x1 - s.x0, dy = s.y1 - s.y0;
        int r = (int)std::lround(std::sqrt((double)dx * dx + (double)dy * dy));
        minX = s.x0 - r; maxX = s.x0 + r;
        minY = s.y0 - r; maxY = s.y0 + r;
    } else {
        minX = std::min(s.x0, s.x1); maxX = std::max(s.x0, s.x1);
        minY = std::min(s.y0, s.y1); maxY = std::max(s.y0, s.y1);
    }
}

bool hitTestShape(const Shape& s, int px, int py) {
    int minX, minY, maxX, maxY;
    getShapeBounds(s, minX, minY, maxX, maxY);
    return px >= minX - 4 && px <= maxX + 4 && py >= minY - 4 && py <= maxY + 4;
}

HandleType hitTestHandles(const Shape& s, int px, int py) {
    int minX, minY, maxX, maxY;
    getShapeBounds(s, minX, minY, maxX, maxY);

    int midX = (minX + maxX) / 2;
    int midY = (minY + maxY) / 2;

    int handles[8][2] = {
        {minX, maxY}, {midX, maxY}, {maxX, maxY},
        {maxX, midY},
        {maxX, minY}, {midX, minY}, {minX, minY},
        {minX, midY}
    };

    const int H_TOL = 8;
    for (int i = 0; i < 8; ++i) {
        if (std::abs(px - handles[i][0]) <= H_TOL && std::abs(py - handles[i][1]) <= H_TOL) {
            return (HandleType)i;
        }
    }

    if (std::abs(px - midX) <= H_TOL && std::abs(py - midY) <= H_TOL) {
        return HANDLE_MOVE;
    }

    if (hitTestShape(s, px, py)) {
        return HANDLE_MOVE;
    }

    return HANDLE_NONE;
}

void applyHandleDrag(Shape& s, HandleType h, int dx, int dy, int curCanvasX, int curCanvasY) {
    if (h == HANDLE_MOVE) {
        s.x0 += dx; s.y0 += dy;
        s.x1 += dx; s.y1 += dy;
        return;
    }

    if (s.type == CIRCLE) {
        s.x1 = curCanvasX;
        s.y1 = curCanvasY;
        return;
    }

    if (s.type == LINE) {
        if (h == HANDLE_NW || h == HANDLE_SW || h == HANDLE_W || h == HANDLE_N) {
            s.x0 += dx; s.y0 += dy;
        } else {
            s.x1 += dx; s.y1 += dy;
        }
        return;
    }

    int& left   = (s.x0 < s.x1) ? s.x0 : s.x1;
    int& right  = (s.x0 < s.x1) ? s.x1 : s.x0;
    int& bottom = (s.y0 < s.y1) ? s.y0 : s.y1;
    int& top    = (s.y0 < s.y1) ? s.y1 : s.y0;

    switch (h) {
        case HANDLE_NW: left += dx; top += dy; break;
        case HANDLE_N:  top += dy; break;
        case HANDLE_NE: right += dx; top += dy; break;
        case HANDLE_E:  right += dx; break;
        case HANDLE_SE: right += dx; bottom += dy; break;
        case HANDLE_S:  bottom += dy; break;
        case HANDLE_SW: left += dx; bottom += dy; break;
        case HANDLE_W:  left += dx; break;
        default: break;
    }
}

void rebuildCanvas() {
    // Re-render canvas from snapshot or commit
}

void commitActiveShape() {
    if (!hasActiveShape) return;
    pushUndo();
    activeColor = activeShape.color;
    activeSize  = activeShape.thickness;
    drawShape(activeShape);
    shapeList.push_back(activeShape);
    hasActiveShape = false;
    statusMessage = std::string(toolNames[activeShape.type]) + " drawn";
}

void deleteActiveShape() {
    if (!hasActiveShape) return;
    hasActiveShape = false;
    statusMessage = "Shape cancelled";
}

// ============================================================================
//  UNDO / CLEAR / SAVE / RESIZE
// ============================================================================
void pushUndo() {
    CanvasSnapshot snap;
    snap.pixels = canvas;
    snap.w = canvasW;
    snap.h = canvasH;
    snap.shapes = shapeList;
    snap.hadActiveShape = hasActiveShape;
    snap.activeShp = activeShape;
    undoStack.push_back(snap);
    if (undoStack.size() > MAX_UNDO) undoStack.erase(undoStack.begin());
}

void undo() {
    if (undoStack.empty()) { statusMessage = "Nothing to undo"; return; }
    if (hasActiveShape) commitActiveShape();

    CanvasSnapshot snap = undoStack.back();
    undoStack.pop_back();

    std::fill(canvas.begin(), canvas.end(), (unsigned char)255);
    int copyW = std::min(snap.w, canvasW);
    int copyH = std::min(snap.h, canvasH);
    for (int y = 0; y < copyH; ++y) {
        std::memcpy(&canvas[(y * canvasW) * 3], &snap.pixels[(y * snap.w) * 3], copyW * 3);
    }
    shapeList = snap.shapes;
    hasActiveShape = false;
    statusMessage = "Undo";
}

void clearCanvas() {
    if (hasActiveShape) commitActiveShape();
    pushUndo();
    std::fill(canvas.begin(), canvas.end(), (unsigned char)255);
    shapeList.clear();
    hasActiveShape = false;
    statusMessage = "Canvas cleared";
}

void resizeCanvas(int newW, int newH) {
    if (newW == canvasW && newH == canvasH) return;
    std::vector<unsigned char> newCanvas(newW * newH * 3, 255);
    int copyW = std::min(canvasW, newW);
    int copyH = std::min(canvasH, newH);
    for (int y = 0; y < copyH; ++y) {
        std::memcpy(&newCanvas[(y * newW) * 3], &canvas[(y * canvasW) * 3], copyW * 3);
    }
    canvas = std::move(newCanvas);
    canvasW = newW;
    canvasH = newH;
}

static void put16(unsigned char* p, unsigned int v) { p[0] = v & 0xFF; p[1] = (v >> 8) & 0xFF; }
static void put32(unsigned char* p, unsigned int v) { put16(p, v & 0xFFFF); put16(p + 2, v >> 16); }

bool saveBMP(const char* filename) {
    if (hasActiveShape) commitActiveShape();

    int rowSize  = (canvasW * 3 + 3) & ~3;          // rows padded to 4 bytes
    int dataSize = rowSize * canvasH;
    unsigned char header[54];
    std::memset(header, 0, sizeof(header));
    header[0] = 'B'; header[1] = 'M';
    put32(header + 2, 54 + dataSize);                // file size
    put32(header + 10, 54);                          // pixel data offset
    put32(header + 14, 40);                          // info header size
    put32(header + 18, canvasW);
    put32(header + 22, canvasH);                    // positive -> bottom-up
    put16(header + 26, 1);                           // planes
    put16(header + 28, 24);                          // bits per pixel
    put32(header + 34, dataSize);

    FILE* f = std::fopen(filename, "wb");
    if (!f) return false;
    std::fwrite(header, 1, 54, f);
    std::vector<unsigned char> row(rowSize, 0);
    for (int y = 0; y < canvasH; ++y) {             // our buffer is bottom-up too
        for (int x = 0; x < canvasW; ++x) {
            int i = (y * canvasW + x) * 3;
            row[x * 3]     = canvas[i + 2];          // BMP stores B, G, R
            row[x * 3 + 1] = canvas[i + 1];
            row[x * 3 + 2] = canvas[i];
        }
        std::fwrite(&row[0], 1, rowSize, f);
    }
    std::fclose(f);
    return true;
}

void saveCanvas() {
    char name[64];
    for (int n = 1; n < 1000; ++n) {                 // find an unused file name
        std::sprintf(name, "painting_%d.bmp", n);
        FILE* test = std::fopen(name, "rb");
        if (!test) break;
        std::fclose(test);
    }
    statusMessage = saveBMP(name) ? std::string("Saved as ") + name : "Save failed!";
}
