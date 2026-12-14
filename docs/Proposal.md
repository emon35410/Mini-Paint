# Project Proposal – CGIP Lab

**Project Title:** Mini Paint – A Raster Drawing Application Using Scan-Conversion and Region-Filling Algorithms

**Member Name:** _[Your Name]_
**Student ID:** _[Your ID]_
**Course:** Computer Graphics & Image Processing Lab

---

## 1. Introduction
Paint programs such as MS Paint hide the work of turning a mathematical shape (a line, a circle, an ellipse) into
screen pixels. This project builds a small paint application from scratch. All shapes are rasterized with the
classic algorithms taught in the course, instead of OpenGL's built-in primitives.

## 2. Objectives
- Implement **Bresenham's line algorithm** to draw lines, rectangles, and freehand strokes.
- Implement the **midpoint circle** and **midpoint ellipse** algorithms using symmetry.
- Implement **flood fill** and **boundary fill**, and compare 4-connected and 8-connected filling.
- Build an interactive GUI with mouse and keyboard input, a colour palette, brush sizes, undo, and image saving.

## 3. Proposed Methodology
1. **Frame buffer:** keep the canvas as a 2D RGB pixel array in memory and show it each frame with `glDrawPixels`.
   The fill algorithms read pixel colours back from this array.
2. **Scan conversion:** write a `setPixel()` routine. All drawing goes through it, using:
   - Bresenham (integer decision parameter, all octants) for lines and rectangle edges,
   - midpoint circle (8-way symmetry) and midpoint ellipse (Region 1 / Region 2, 4-way symmetry).
3. **Region filling:** stack-based (non-recursive) flood fill and boundary fill with selectable 4/8 connectivity.
4. **Interaction:** use GLUT mouse and motion callbacks for click-and-drag drawing with a live rubber-band preview,
   a tool panel, and keyboard shortcuts.
5. **Extras:** brush thickness, eraser, multi-level undo, clear canvas, and export to 24-bit BMP.

## 4. Tools and Technologies
| Category | Tool |
|---|---|
| Language | C++ |
| Graphics API | OpenGL, GLUT (freeglut) |
| IDE / Compiler | Code::Blocks / MinGW g++ |
| Version control | Git |

## 5. Expected Outcome
A working desktop paint application where the user can:
- draw freehand, lines, rectangles, circles, and ellipses in different colours and thicknesses,
- fill closed regions with flood fill or boundary fill (4- or 8-connected),
- erase, undo, clear, and save drawings as image files.

The project will show the course's scan-conversion and area-filling algorithms working in practice.

## 6. Timeline
| Week | Work |
|---|---|
| 1 | Window setup, pixel buffer, Bresenham line, pencil |
| 2 | Midpoint circle and ellipse, rectangle, rubber-band preview |
| 3 | Flood fill and boundary fill, palette, UI panel *(progress update – 8 Nov)* |
| 4 | Undo, eraser, BMP save, testing, README, slides, demo video *(final – 25 Nov)* |
