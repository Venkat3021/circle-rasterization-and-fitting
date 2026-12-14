# Articulus C++ Assignment — Native macOS Edition

**Candidate:** Venkata Reddy Boddu  
**Platform:** macOS on Apple Silicon  
**Language:** C++17  
**Graphics:** Apple's GLUT and OpenGL frameworks  
**Build tools:** Xcode Command Line Tools / Clang

## Contents
- `src/main.cpp` — both interactive application modes
- `build.sh` — native macOS build script
- `Documentation/Algorithm_Explanation.pdf`
- `Documentation/Testing_Report.pdf`
- `Documentation/Screenshots/` — screenshots supplied during testing

## Requirements
- macOS with Apple's GLUT and OpenGL framework headers available
- Xcode Command Line Tools (`xcode-select --install`)

## Build
From Terminal, change into this folder and run:
```bash
chmod +x build.sh
./build.sh
```

## Run
```bash
./build/ArticulusCircle
./build/ArticulusCircle --fit
```

## Controls
### Problem 1 — Circle Rasterization
- Hold the left mouse button and drag to define the circle centre and radius.
- Release to select grid points near the circumference.
- Blue: user-defined circle; red: inner and outer circles.
- Begin another drag to reset and draw a new circle.

### Problem 2 — Best-Fit Circle
- Click grid points to toggle gray/blue selection.
- Press `G` to calculate and display the least-squares circle.
- Press `C` to clear the selections and fitted circle.
- Fewer than three selected points, collinear points, and invalid fits display a validation message.
- Press Escape to quit.

## Algorithm overview
Problem 1 maps a 20 × 20 logical grid into window coordinates. It compares each grid point's radial distance to the requested radius and selects points within a tolerance of 0.55 grid spacing. If none fall within the tolerance, the nearest radial point is selected. The minimum and maximum selected-point distances define inner and outer radii.

Problem 2 fits `x² + y² + A x + B y + C = 0` using least-squares normal equations. A 3 × 3 linear system is solved using Gaussian elimination with partial pivoting. The centre is `(-A/2, -B/2)` and radius is `sqrt((A²+B²)/4 - C)`.

## Platform note
The assignment's original brief recommends Windows and includes a Visual Studio 2013 skeleton. This submission is a native macOS implementation with build/run instructions, as permitted by the brief for non-Windows development. Apple's OpenGL framework is deprecated, although GLUT/OpenGL may remain available in supported macOS SDKs.
