#pragma once

#include "types.h"
#include "state.h"

// ============================================================================
//  UI DRAWING HELPERS & ORIGINAL PANEL RENDERING
// ============================================================================
void drawText(int x, int y, const std::string& s, void* font = GLUT_BITMAP_HELVETICA_12);
void fillRect(int x, int y, int w, int h);
void outlineRect(int x, int y, int w, int h);
void drawSelectionBox(int x0, int y0, int x1, int y1);

std::string buttonLabel(const Button& b);
void initButtons();
void drawPanel();
void drawStatusBar();
void selectTool(Tool t);
void changeBrushSize(int delta);
void handlePanelClick(int x, int y, int button);
