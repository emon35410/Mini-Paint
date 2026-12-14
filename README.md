# Mini Paint – CGIP Lab Project

Mini Paint is a simple paint program written in C++ with OpenGL and GLUT (freeglut).
Every shape is drawn **pixel by pixel** using standard computer graphics algorithms:

| Feature | Algorithm |
|---|---|
| Pencil, Line, Rectangle | Bresenham's line drawing algorithm |
| Circle | Midpoint circle algorithm (8-way symmetry) |
| Ellipse | Midpoint ellipse algorithm (Region 1 and Region 2) |
| Flood Fill | 4- or 8-connected flood fill (uses an explicit stack, no recursion) |
| Boundary Fill | 4- or 8-connected boundary fill (uses an explicit stack, no recursion) |
| Eraser | Thick Bresenham strokes drawn in white |

---

## 📁 Modular Project Structure

The project has been organized into clean, maintainable modules:

| File | Description |
|---|---|
| **`types.h`** | Data structures (`Color`, `Shape`, `Button`, `CanvasSnapshot`), palette definitions, and window layout constants |
| **`state.h` / `state.cpp`** | Global application state (canvas buffers, active tools, colors, undo history) |
| **`algorithms.h` / `algorithms.cpp`** | Core Computer Graphics algorithms (Bresenham, Midpoint Circle/Ellipse, Flood & Boundary Fill) |
| **`canvas.h` / `canvas.cpp`** | Framebuffer manipulation (`setPixel`, `plot`), shape moving/resizing, undo, BMP saving |
| **`ui.h` / `ui.cpp`** | Original tool panel, buttons, palette swatch grid, and status bar rendering |
| **`main.cpp`** | GLUT initialization, event handlers (`mouse`, `motion`, `keyboard`, `display`) |

---

## ✨ Features

- **Interactive Shape Moving & Resizing**: When you draw a Circle, Rectangle, Ellipse, or Line, the shape stays active with control handles.
  - **Drag inside the shape** to reposition it anywhere on the canvas.
  - **Drag handles** to resize it.
  - Press **Enter** or click outside to commit it to the canvas.
  - Press **Esc** or **Delete** to discard.
- **Original 16-colour Palette**: Left-click for drawing colour, right-click for boundary colour.
- **Brush Size 1–10**: Adjust with `+` / `-` keys or the panel buttons.
- **Connectivity**: Toggle 4- or 8-connected fills with `4` / `8` keys or the panel button.
- **Multi-level Undo**: Revert previous actions with `Ctrl+Z` or `U`.
- **Canvas Clear**: Clear with `N` or the Clear button.
- **BMP Export**: Save canvas as 24-bit uncompressed `.bmp` with `S`.

---

## How to Build and Run

### Option A – Windows (MinGW / MSYS2)
Run [build.bat](file:///c:/Users/Foreign%20Laptop/.gemini/antigravity/scratch/mini-paint/build.bat) or execute:
```bash
g++ main.cpp state.cpp algorithms.cpp canvas.cpp ui.cpp -o MiniPaint.exe -O2 -Wall -lfreeglut -lopengl32 -lglu32
./MiniPaint.exe
```

### Option B – Code::Blocks (Windows)
1. Add all `.cpp` and `.h` files to your project (`Project -> Add files...`).
2. Add linker libraries: `freeglut`, `opengl32`, `glu32`.
3. Build and run with **F9**.

### Option C – Linux
```bash
sudo apt install build-essential freeglut3-dev
g++ main.cpp state.cpp algorithms.cpp canvas.cpp ui.cpp -o MiniPaint -O2 -Wall -lglut -lGLU -lGL
./MiniPaint
```

---

## Controls

| Action | Mouse / Key |
|---|---|
| Select a tool | Click its button, or press `P` Pencil · `L` Line · `R` Rectangle · `C` Circle · `E` Ellipse · `F` Flood Fill · `B` Boundary Fill · `X` Eraser |
| Draw a line or rectangle | Drag from the start point to the end point |
| Draw a circle | Click the centre and drag outwards to set the radius |
| Draw an ellipse | Drag a bounding box |
| Move shape | Click & drag inside the shape after drawing |
| Resize shape | Drag any of the 8 bounding box handles |
| Commit shape | Press `Enter` or click on the canvas |
| Cancel shape | Press `Esc` or `Delete` |
| Fill | Click inside a region |
| Drawing colour | Left-click a palette swatch |
| Boundary colour | Right-click a palette swatch |
| Brush size | `+` / `-` keys or the panel buttons |
| 4- / 8-connected fill | `4` / `8` keys or the panel button |
| Undo | `Ctrl+Z` or `U` |
| Clear canvas | `N` or the Clear button |
| Save as BMP | `S` (saved as `painting_N.bmp`) |
| Quit | `Esc` (when no shape is active) |
