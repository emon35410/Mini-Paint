/*
 * ============================================================================
 *  Mini Paint  -  CGIP Lab Project
 *  Language : C++
 *  Library  : OpenGL + GLUT (freeglut)
 *
 *  A simple raster paint program in which every shape is drawn pixel by pixel
 *  with classic computer-graphics algorithms:
 *
 *      Pencil / Line / Rectangle  ->  Bresenham's line drawing algorithm
 *      Circle                     ->  Midpoint circle algorithm (8-way symmetry)
 *      Ellipse                    ->  Midpoint ellipse algorithm (2 regions)
 *      Flood Fill                 ->  4 / 8-connected flood fill (stack based)
 *      Boundary Fill              ->  4 / 8-connected boundary fill (stack based)
 *
 *  The drawing area is stored in our own pixel buffer (frame buffer) so the
 *  fill algorithms can read pixel colours back. The buffer is shown on screen
 *  each frame with glDrawPixels().
 * ============================================================================
 */

#include "types.h"
#include "state.h"
#include "algorithms.h"
#include "canvas.h"
#include "ui.h"

// ============================================================================
//  GLUT callbacks
// ============================================================================
void display() {
    glClearColor(0.8f, 0.8f, 0.8f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // 1) show the canvas pixel buffer
    glRasterPos2i(CANVAS_X, CANVAS_Y);
    glDrawPixels(canvasW, canvasH, GL_RGB, GL_UNSIGNED_BYTE, &canvas[0]);

    // 2) rubber-band preview of the shape being dragged (not yet committed)
    if (dragging && !hasActiveShape && isShapeTool(currentTool)) {
        previewMode = true;
        activeColor = drawColor;
        activeSize  = brushSize;
        glColor3ub(drawColor.r, drawColor.g, drawColor.b);
        glBegin(GL_POINTS);
        drawShape(currentTool, startX, startY, curX, curY);
        glEnd();
        previewMode = false;
    }

    // 3) active shape preview with live move/resize handles
    if (hasActiveShape) {
        previewMode = true;
        glColor3ub(activeShape.color.r, activeShape.color.g, activeShape.color.b);
        glBegin(GL_POINTS);
        drawShape(activeShape);
        glEnd();
        previewMode = false;

        int bx0, by0, bx1, by1;
        getShapeBounds(activeShape, bx0, by0, bx1, by1);
        drawSelectionBox(bx0, by0, bx1, by1);
    }

    // 4) user interface (Original UI layout)
    drawPanel();
    drawStatusBar();

    glutSwapBuffers();
}

void reshape(int w, int h) {
    if (w < 400) w = 400;
    if (h < 400) h = 400;
    winW = w;
    winH = h;
    int newCanvasW = winW - PANEL_W;
    int newCanvasH = winH - STATUS_H;
    if (newCanvasW > 0 && newCanvasH > 0) {
        resizeCanvas(newCanvasW, newCanvasH);
    }
    initButtons();

    glViewport(0, 0, winW, winH);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, winW, 0, winH);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glutPostRedisplay();
}

void mouse(int button, int state, int mx, int my) {
    int x = mx, y = winH - my;                  // GLUT y is top-down -> flip
    int cx = x - CANVAS_X, cy = y - CANVAS_Y;    // canvas coordinates

    if (state == GLUT_DOWN) {
        if (x < PANEL_W && y > STATUS_H) {       // click on the tool panel
            handlePanelClick(x, y, button);
            glutPostRedisplay();
            return;
        }
        if (button != GLUT_LEFT_BUTTON || !inCanvas(cx, cy)) return;

        // If a shape was active, check if user clicked on it to move/resize it
        if (hasActiveShape) {
            HandleType h = hitTestHandles(activeShape, cx, cy);
            if (h != HANDLE_NONE) {
                activeHandle = h;
                dragging = true;
                dragLastCanvasX = cx; dragLastCanvasY = cy;
                glutPostRedisplay();
                return;
            } else {
                commitActiveShape();
            }
        }

        switch (currentTool) {
            case FLOOD_FILL:
                pushUndo();
                floodFill(cx, cy, drawColor);
                statusMessage = "Flood fill done";
                break;
            case BOUNDARY_FILL:
                pushUndo();
                boundaryFill(cx, cy, drawColor, boundaryColor);
                statusMessage = "Boundary fill done";
                break;
            case PENCIL:
            case ERASER:
                pushUndo();
                dragging = true;
                lastX = cx; lastY = cy;
                setupBrush();
                plot(cx, cy);
                break;
            default:                             // shape tools
                dragging = true;
                startX = curX = cx;
                startY = curY = cy;
                break;
        }
    } else if (state == GLUT_UP && button == GLUT_LEFT_BUTTON && dragging) {
        dragging = false;

        if (hasActiveShape && activeHandle != HANDLE_NONE) {
            activeHandle = HANDLE_NONE;
        } else if (isShapeTool(currentTool)) {
            // Interactive shape placement: shape is ready to be moved or resized!
            hasActiveShape = true;
            activeShape.id = nextShapeId++;
            activeShape.type = currentTool;
            activeShape.x0 = startX; activeShape.y0 = startY;
            activeShape.x1 = cx;     activeShape.y1 = cy;
            activeShape.color = drawColor;
            activeShape.thickness = brushSize;
            statusMessage = "Shape drawn. Drag to move, handles to resize, Enter/click to commit.";
        }
    }
    glutPostRedisplay();
}

void motion(int mx, int my) {                    // mouse moved with button held
    int cx = mx - CANVAS_X, cy = (winH - my) - CANVAS_Y;
    mouseX = cx; mouseY = cy;
    if (dragging) {
        int dx = cx - dragLastCanvasX;
        int dy = cy - dragLastCanvasY;
        dragLastCanvasX = cx;
        dragLastCanvasY = cy;

        if (hasActiveShape && activeHandle != HANDLE_NONE) {
            applyHandleDrag(activeShape, activeHandle, dx, dy, cx, cy);
        } else if (currentTool == PENCIL || currentTool == ERASER) {
            setupBrush();
            bresenhamLine(lastX, lastY, cx, cy); // connect points -> no gaps
            lastX = cx; lastY = cy;
        } else {
            curX = cx; curY = cy;
        }
    }
    glutPostRedisplay();
}

void passiveMotion(int mx, int my) {             // mouse moved, no button
    int x = mx, y = winH - my;
    mouseX = x - CANVAS_X; mouseY = y - CANVAS_Y;

    hoverButton = -1;
    for (size_t i = 0; i < buttons.size(); ++i)
        if (buttons[i].contains(x, y)) hoverButton = buttons[i].id;

    if (inCanvas(mouseX, mouseY)) {
        if (hasActiveShape) {
            HandleType h = hitTestHandles(activeShape, mouseX, mouseY);
            if (h == HANDLE_MOVE) glutSetCursor(GLUT_CURSOR_CROSSHAIR);
            else if (h != HANDLE_NONE) glutSetCursor(GLUT_CURSOR_INFO);
            else glutSetCursor(GLUT_CURSOR_CROSSHAIR);
        } else {
            glutSetCursor(GLUT_CURSOR_CROSSHAIR);
        }
    } else {
        glutSetCursor(GLUT_CURSOR_LEFT_ARROW);
    }

    glutPostRedisplay();
}

void keyboard(unsigned char key, int, int) {
    if (key == 13) {                                           // Enter: commit active shape
        if (hasActiveShape) commitActiveShape();
        glutPostRedisplay();
        return;
    }
    if (key == 26) { undo(); glutPostRedisplay(); return; }   // Ctrl + Z
    if (key == 27) {                                           // Esc: cancel active shape or quit
        if (hasActiveShape) { deleteActiveShape(); glutPostRedisplay(); return; }
        std::exit(0);
    }
    if (key == 127 || key == 8) {                              // Delete / Backspace
        if (hasActiveShape) { deleteActiveShape(); glutPostRedisplay(); return; }
        clearCanvas();
        glutPostRedisplay();
        return;
    }

    switch (std::tolower(key)) {
        case 'p': selectTool(PENCIL);        break;
        case 'l': selectTool(LINE);          break;
        case 'r': selectTool(RECTANGLE);     break;
        case 'c': selectTool(CIRCLE);        break;
        case 'e': selectTool(ELLIPSE);       break;
        case 'f': selectTool(FLOOD_FILL);    break;
        case 'b': selectTool(BOUNDARY_FILL); break;
        case 'x': selectTool(ERASER);        break;
        case 'u': undo();                    break;
        case 'n': clearCanvas();             break;
        case 's': saveCanvas();              break;
        case '+': case '=': changeBrushSize(+1); break;
        case '-': case '_': changeBrushSize(-1); break;
        case '4': eightConnected = false; statusMessage = "4-connected fill"; break;
        case '8': eightConnected = true;  statusMessage = "8-connected fill"; break;
        default: break;
    }
    glutPostRedisplay();
}

// ============================================================================
//  main
// ============================================================================
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(winW, winH);
    glutInitWindowPosition(100, 40);
    glutCreateWindow("Mini Paint - CGIP Lab Project");

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);       // canvas rows are tightly packed
    glPointSize(1.0f);
    initButtons();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutPassiveMotionFunc(passiveMotion);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
