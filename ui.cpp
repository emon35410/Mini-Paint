#include "ui.h"
#include "canvas.h"

// ============================================================================
//  UI drawing helpers
// ============================================================================
void drawText(int x, int y, const std::string& s, void* font) {
    glRasterPos2i(x, y);
    for (size_t i = 0; i < s.size(); ++i) glutBitmapCharacter(font, s[i]);
}

void fillRect(int x, int y, int w, int h) { glRecti(x, y, x + w, y + h); }

static void fillGradientRect(int x, int y, int w, int h,
                             unsigned char rTop, unsigned char gTop, unsigned char bTop,
                             unsigned char rBot, unsigned char gBot, unsigned char bBot) {
    glBegin(GL_QUADS);
    glColor3ub(rBot, gBot, bBot);
    glVertex2i(x, y);
    glVertex2i(x + w, y);
    glColor3ub(rTop, gTop, bTop);
    glVertex2i(x + w, y + h);
    glVertex2i(x, y + h);
    glEnd();
}

void outlineRect(int x, int y, int w, int h) {
    glBegin(GL_LINE_LOOP);
    glVertex2f(x + 0.5f, y + 0.5f);
    glVertex2f(x + w - 0.5f, y + 0.5f);
    glVertex2f(x + w - 0.5f, y + h - 0.5f);
    glVertex2f(x + 0.5f, y + h - 0.5f);
    glEnd();
}

static void drawDivider(int y) {
    glColor3ub(48, 53, 66);
    glBegin(GL_LINES);
    glVertex2i(10, y);
    glVertex2i(PANEL_W - 10, y);
    glEnd();
}

static void drawButtonIcon(int id, int cx, int cy, bool selected) {
    if (selected) glColor3ub(255, 255, 255);
    else          glColor3ub(180, 190, 210);

    switch (id) {
        case PENCIL:
            // Diagonal pencil stroke
            glBegin(GL_LINES);
            glVertex2i(cx - 4, cy - 4); glVertex2i(cx + 4, cy + 4);
            glVertex2i(cx - 4, cy - 4); glVertex2i(cx - 1, cy - 4);
            glVertex2i(cx - 4, cy - 4); glVertex2i(cx - 4, cy - 1);
            glEnd();
            break;
        case LINE:
            glBegin(GL_LINES);
            glVertex2i(cx - 5, cy - 4); glVertex2i(cx + 5, cy + 4);
            glEnd();
            fillRect(cx - 6, cy - 5, 3, 3);
            fillRect(cx + 4, cy + 3, 3, 3);
            break;
        case RECTANGLE:
            outlineRect(cx - 5, cy - 4, 10, 8);
            break;
        case CIRCLE: {
            glBegin(GL_LINE_LOOP);
            for (int k = 0; k < 16; ++k) {
                float a = (float)k * 6.2831853f / 16.0f;
                glVertex2f(cx + 4.5f * std::cos(a), cy + 4.5f * std::sin(a));
            }
            glEnd();
            break;
        }
        case ELLIPSE: {
            glBegin(GL_LINE_LOOP);
            for (int k = 0; k < 16; ++k) {
                float a = (float)k * 6.2831853f / 16.0f;
                glVertex2f(cx + 5.5f * std::cos(a), cy + 3.2f * std::sin(a));
            }
            glEnd();
            break;
        }
        case FLOOD_FILL:
            // Paint bucket / filled diamond
            glBegin(GL_POLYGON);
            glVertex2i(cx, cy + 4);
            glVertex2i(cx + 4, cy);
            glVertex2i(cx, cy - 4);
            glVertex2i(cx - 4, cy);
            glEnd();
            break;
        case BOUNDARY_FILL:
            // Outlined square with inner dot
            outlineRect(cx - 5, cy - 4, 10, 8);
            fillRect(cx - 2, cy - 1, 4, 3);
            break;
        case ERASER:
            // Tilted eraser block
            outlineRect(cx - 5, cy - 3, 10, 6);
            fillRect(cx, cy - 3, 5, 6);
            break;
        case BTN_UNDO:
            // Left curved arrow
            glBegin(GL_LINES);
            glVertex2i(cx - 4, cy + 1); glVertex2i(cx + 4, cy + 1);
            glVertex2i(cx + 4, cy + 1); glVertex2i(cx + 4, cy - 3);
            glVertex2i(cx - 4, cy + 1); glVertex2i(cx - 1, cy + 4);
            glVertex2i(cx - 4, cy + 1); glVertex2i(cx - 1, cy - 2);
            glEnd();
            break;
        case BTN_CLEAR:
            // Crisp X icon
            glBegin(GL_LINES);
            glVertex2i(cx - 4, cy - 4); glVertex2i(cx + 4, cy + 4);
            glVertex2i(cx - 4, cy + 4); glVertex2i(cx + 4, cy - 4);
            glEnd();
            break;
        case BTN_SAVE:
            // Floppy / disk outline
            outlineRect(cx - 4, cy - 4, 9, 9);
            fillRect(cx - 2, cy + 1, 5, 3);
            break;
        case BTN_CONNECTIVITY:
            // 4-way or 8-way connectivity star
            glBegin(GL_LINES);
            glVertex2i(cx - 4, cy); glVertex2i(cx + 5, cy);
            glVertex2i(cx, cy - 4); glVertex2i(cx, cy + 5);
            if (eightConnected) {
                glVertex2i(cx - 3, cy - 3); glVertex2i(cx + 4, cy + 4);
                glVertex2i(cx - 3, cy + 3); glVertex2i(cx + 4, cy - 4);
            }
            glEnd();
            break;
        default:
            break;
    }
}

static const char* buttonShortcut(int id) {
    switch (id) {
        case PENCIL:        return "P";
        case LINE:          return "L";
        case RECTANGLE:     return "R";
        case CIRCLE:        return "C";
        case ELLIPSE:       return "E";
        case FLOOD_FILL:    return "F";
        case BOUNDARY_FILL: return "B";
        case ERASER:        return "X";
        case BTN_UNDO:      return "U";
        case BTN_CLEAR:     return "N";
        case BTN_SAVE:      return "S";
        default:            return "";
    }
}

void drawSelectionBox(int x0, int y0, int x1, int y1) {
    int minX = std::min(x0, x1);
    int maxX = std::max(x0, x1);
    int minY = std::min(y0, y1);
    int maxY = std::max(y0, y1);

    int sx0 = minX + CANVAS_X;
    int sy0 = minY + CANVAS_Y;
    int sx1 = maxX + CANVAS_X;
    int sy1 = maxY + CANVAS_Y;

    // Dual-tone dashed bounding box
    glEnable(GL_LINE_STIPPLE);
    glLineStipple(1, 0x0F0F);
    glColor3ub(25, 30, 42);
    glBegin(GL_LINE_LOOP);
    glVertex2i(sx0, sy0);
    glVertex2i(sx1, sy0);
    glVertex2i(sx1, sy1);
    glVertex2i(sx0, sy1);
    glEnd();

    glLineStipple(1, 0xF0F0);
    glColor3ub(59, 130, 246);
    glBegin(GL_LINE_LOOP);
    glVertex2i(sx0, sy0);
    glVertex2i(sx1, sy0);
    glVertex2i(sx1, sy1);
    glVertex2i(sx0, sy1);
    glEnd();
    glDisable(GL_LINE_STIPPLE);

    // 8 resize handles
    int midX = (sx0 + sx1) / 2;
    int midY = (sy0 + sy1) / 2;
    int hPoints[8][2] = {
        {sx0, sy1}, {midX, sy1}, {sx1, sy1},
        {sx1, midY},
        {sx1, sy0}, {midX, sy0}, {sx0, sy0},
        {sx0, midY}
    };

    const int HSIZE = 3;
    for (int i = 0; i < 8; ++i) {
        int hx = hPoints[i][0];
        int hy = hPoints[i][1];
        glColor3ub(37, 99, 235);
        fillRect(hx - HSIZE - 1, hy - HSIZE - 1, (HSIZE + 1) * 2, (HSIZE + 1) * 2);
        glColor3ub(255, 255, 255);
        fillRect(hx - HSIZE, hy - HSIZE, HSIZE * 2, HSIZE * 2);
    }

    // Subtle center move crosshair
    glColor3ub(59, 130, 246);
    glBegin(GL_LINES);
    glVertex2i(midX - 5, midY); glVertex2i(midX + 6, midY);
    glVertex2i(midX, midY - 5); glVertex2i(midX, midY + 6);
    glEnd();
}

std::string buttonLabel(const Button& b) {
    if (b.id == BTN_CONNECTIVITY) return eightConnected ? "8-connected" : "4-connected";
    return b.label;
}

void initButtons() {
    buttons.clear();

    // 1) TOOLS (8 buttons)
    for (int i = 0; i < TOOL_COUNT; ++i) {
        Button b;
        b.x = 10; b.w = 136; b.h = 25;
        b.y = winH - 52 - (i + 1) * 28 + 3;
        b.label = toolNames[i];
        b.id = i;
        buttons.push_back(b);
    }

    // 2) ACTIONS (Undo, Clear, Save BMP)
    const char* actionNames[3] = {"Undo", "Clear", "Save BMP"};
    for (int i = 0; i < 3; ++i) {
        Button b;
        b.x = 10; b.w = 136; b.h = 24;
        b.y = winH - 301 - (i + 1) * 27 + 3;
        b.label = actionNames[i];
        b.id = TOOL_COUNT + i;
        buttons.push_back(b);
    }

    // 3) BRUSH SIZE (- / +) & CONNECTIVITY
    int sizeY = winH - 431;
    Button minus = {10,  sizeY, 28, 24, "-", BTN_SIZE_DOWN};
    Button plus  = {118, sizeY, 28, 24, "+", BTN_SIZE_UP};
    Button conn  = {10,  winH - 459, 136, 24, "", BTN_CONNECTIVITY};
    buttons.push_back(minus);
    buttons.push_back(plus);
    buttons.push_back(conn);
}

void drawPanel() {
    // 1) Smooth dark slate gradient sidebar background
    fillGradientRect(0, STATUS_H, PANEL_W, winH - STATUS_H,
                     36, 40, 50,
                     26, 29, 38);

    // Crisp right edge divider between panel and canvas
    glColor3ub(58, 64, 80);
    glBegin(GL_LINES);
    glVertex2i(PANEL_W - 1, STATUS_H);
    glVertex2i(PANEL_W - 1, winH);
    glEnd();

    // 2) Top brand header
    glColor3ub(241, 245, 249);
    drawText(12, winH - 22, "MINI PAINT", GLUT_BITMAP_HELVETICA_12);
    glColor3ub(59, 130, 246);
    fillRect(12, winH - 29, 36, 2);
    drawDivider(winH - 34);

    // Section headers & dividers
    glColor3ub(138, 148, 168);
    drawText(12, winH - 46, "TOOLS", GLUT_BITMAP_HELVETICA_10);
    drawDivider(winH - 282);

    glColor3ub(138, 148, 168);
    drawText(12, winH - 295, "ACTIONS", GLUT_BITMAP_HELVETICA_10);
    drawDivider(winH - 388);

    glColor3ub(138, 148, 168);
    drawText(12, winH - 401, "BRUSH & FILL", GLUT_BITMAP_HELVETICA_10);
    drawDivider(winH - 468);

    glColor3ub(138, 148, 168);
    drawText(12, winH - 481, "PALETTE", GLUT_BITMAP_HELVETICA_10);

    // 3) Buttons with icons, hover highlights & active indicator bar
    for (size_t i = 0; i < buttons.size(); ++i) {
        const Button& b = buttons[i];
        bool selected = (b.id < TOOL_COUNT && b.id == (int)currentTool) ||
                        (b.id == BTN_CONNECTIVITY && eightConnected);
        bool hover    = (b.id == hoverButton);

        if (selected) {
            fillGradientRect(b.x, b.y, b.w, b.h, 66, 138, 250, 46, 114, 224);
            glColor3ub(147, 197, 253);
            fillRect(b.x, b.y, 3, b.h);
            glColor3ub(96, 165, 250);
            outlineRect(b.x, b.y, b.w, b.h);
        } else if (hover) {
            fillGradientRect(b.x, b.y, b.w, b.h, 66, 73, 90, 56, 62, 77);
            glColor3ub(95, 104, 128);
            outlineRect(b.x, b.y, b.w, b.h);
        } else {
            fillGradientRect(b.x, b.y, b.w, b.h, 48, 53, 66, 42, 46, 58);
            glColor3ub(60, 66, 82);
            outlineRect(b.x, b.y, b.w, b.h);
        }

        // Mini vector icon (for wide buttons)
        bool hasIcon = (b.w > 40);
        if (hasIcon) {
            drawButtonIcon(b.id, b.x + 15, b.y + b.h / 2, selected);
        }

        // Button label
        glColor3ub(selected ? 255 : 226, selected ? 255 : 232, selected ? 255 : 242);
        std::string label = buttonLabel(b);
        int textX = hasIcon ? (b.x + 28) : (b.x + b.w / 2 - 3);
        drawText(textX, b.y + b.h / 2 - 4, label);

        // Subtle right-aligned shortcut hint
        const char* sc = buttonShortcut(b.id);
        if (sc[0] != '\0') {
            glColor3ub(selected ? 210 : 128, selected ? 228 : 138, selected ? 255 : 158);
            drawText(b.x + b.w - 15, b.y + b.h / 2 - 4, sc, GLUT_BITMAP_HELVETICA_10);
        }
    }

    // 4) Brush size display pill with live preview dot
    int sizeY = winH - 431;
    glColor3ub(32, 36, 46);
    fillRect(42, sizeY, 72, 24);
    glColor3ub(56, 62, 78);
    outlineRect(42, sizeY, 72, 24);

    char sizeText[32];
    std::sprintf(sizeText, "Size %d", brushSize);
    glColor3ub(226, 232, 242);
    drawText(48, sizeY + 8, sizeText, GLUT_BITMAP_HELVETICA_10);

    int dotHalf = std::min(6, std::max(1, brushSize / 2 + 1));
    glColor3ub(drawColor.r, drawColor.g, drawColor.b);
    fillRect(102 - dotHalf, sizeY + 12 - dotHalf, dotHalf * 2, dotHalf * 2);
    glColor3ub(140, 150, 170);
    outlineRect(102 - dotHalf - 1, sizeY + 12 - dotHalf - 1, dotHalf * 2 + 2, dotHalf * 2 + 2);

    // 5) 16-colour Palette (4x4 grid)
    int pTop = getPaletteTop();
    for (int i = 0; i < PALETTE_SIZE; ++i) {
        int col = i % 4, row = i / 4;
        int x = 10 + col * (SWATCH_W + SWATCH_GAP);
        int y = pTop - row * (SWATCH_H + SWATCH_GAP) - SWATCH_H;

        glColor3ub(palette[i].r, palette[i].g, palette[i].b);
        fillRect(x, y, SWATCH_W, SWATCH_H);

        if (palette[i] == drawColor) {
            glColor3ub(250, 204, 21); // Gold highlight for active draw colour
            outlineRect(x, y, SWATCH_W, SWATCH_H);
            outlineRect(x - 1, y - 1, SWATCH_W + 2, SWATCH_H + 2);
        } else if (palette[i] == boundaryColor) {
            glColor3ub(56, 189, 248); // Sky-blue highlight for boundary colour
            outlineRect(x, y, SWATCH_W, SWATCH_H);
        } else {
            glColor3ub(20, 23, 30);
            outlineRect(x, y, SWATCH_W, SWATCH_H);
        }
    }

    // 6) Current Colour & Border cards (side-by-side)
    int cardY = winH - 624;
    // Draw card
    glColor3ub(38, 42, 54);
    fillRect(10, cardY, 66, 26);
    glColor3ub(58, 64, 80);
    outlineRect(10, cardY, 66, 26);
    glColor3ub(drawColor.r, drawColor.g, drawColor.b);
    fillRect(14, cardY + 4, 18, 18);
    glColor3ub(190, 200, 215);
    outlineRect(14, cardY + 4, 18, 18);
    glColor3ub(220, 226, 238);
    drawText(36, cardY + 9, "Draw", GLUT_BITMAP_HELVETICA_10);

    // Border card
    glColor3ub(38, 42, 54);
    fillRect(80, cardY, 66, 26);
    glColor3ub(58, 64, 80);
    outlineRect(80, cardY, 66, 26);
    glColor3ub(boundaryColor.r, boundaryColor.g, boundaryColor.b);
    fillRect(84, cardY + 4, 18, 18);
    glColor3ub(190, 200, 215);
    outlineRect(84, cardY + 4, 18, 18);
    glColor3ub(220, 226, 238);
    drawText(106, cardY + 9, "Bord", GLUT_BITMAP_HELVETICA_10);

    // Subtle hint footer
    glColor3ub(130, 140, 160);
    drawText(12, cardY - 14, "L: Colour   R: Border", GLUT_BITMAP_HELVETICA_10);
}

void drawStatusBar() {
    // Dark slate status bar with subtle top border
    glColor3ub(22, 25, 33);
    fillRect(0, 0, winW, STATUS_H);
    glColor3ub(54, 60, 76);
    glBegin(GL_LINES);
    glVertex2i(0, STATUS_H - 1);
    glVertex2i(winW, STATUS_H - 1);
    glEnd();

    // Active tool pill badge
    glColor3ub(52, 118, 230);
    fillRect(10, 4, 86, 18);
    glColor3ub(255, 255, 255);
    drawText(16, 9, toolNames[currentTool], GLUT_BITMAP_HELVETICA_10);

    // Status info
    char buf[256];
    if (inCanvas(mouseX, mouseY))
        std::sprintf(buf, "Size: %d px   |   %s   |   Pos: (%d, %d)   |   %s",
                     brushSize,
                     eightConnected ? "8-connected" : "4-connected",
                     mouseX, mouseY, statusMessage.c_str());
    else
        std::sprintf(buf, "Size: %d px   |   %s   |   %s",
                     brushSize,
                     eightConnected ? "8-connected" : "4-connected",
                     statusMessage.c_str());
    glColor3ub(210, 218, 232);
    drawText(106, 9, buf, GLUT_BITMAP_HELVETICA_10);
}

void selectTool(Tool t) {
    if (hasActiveShape) commitActiveShape();
    currentTool = t;
    statusMessage = std::string(toolNames[t]) + " selected";
}

void changeBrushSize(int delta) {
    brushSize += delta;
    if (brushSize < 1)  brushSize = 1;
    if (brushSize > 10) brushSize = 10;
    if (hasActiveShape) activeShape.thickness = brushSize;
}

void handlePanelClick(int x, int y, int button) {
    int pTop = getPaletteTop();
    // palette swatches
    for (int i = 0; i < PALETTE_SIZE; ++i) {
        int col = i % 4, row = i / 4;
        int sx = 10 + col * (SWATCH_W + SWATCH_GAP);
        int sy = pTop - row * (SWATCH_H + SWATCH_GAP) - SWATCH_H;
        if (x >= sx && x <= sx + SWATCH_W && y >= sy && y <= sy + SWATCH_H) {
            if (button == GLUT_RIGHT_BUTTON) {
                boundaryColor = palette[i];
                statusMessage = "Boundary colour changed";
            } else {
                drawColor = palette[i];
                if (hasActiveShape) activeShape.color = drawColor;
                statusMessage = "Drawing colour changed";
            }
            return;
        }
    }
    if (button != GLUT_LEFT_BUTTON) return;

    // buttons
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (!buttons[i].contains(x, y)) continue;
        int id = buttons[i].id;
        if (id < TOOL_COUNT)              selectTool((Tool)id);
        else if (id == BTN_UNDO)          undo();
        else if (id == BTN_CLEAR)         clearCanvas();
        else if (id == BTN_SAVE)          saveCanvas();
        else if (id == BTN_SIZE_DOWN)     changeBrushSize(-1);
        else if (id == BTN_SIZE_UP)       changeBrushSize(+1);
        else if (id == BTN_CONNECTIVITY)  eightConnected = !eightConnected;
        return;
    }
}
