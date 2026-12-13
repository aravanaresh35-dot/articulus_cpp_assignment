# Circle Rasterization and Best-Fit Circle / Ellipse

C++11, OpenGL and GLUT only. No other libraries.

## Layout
    common/    Grid, geometry, linear solver, drawing, GLUT window host
    problem1/  CircleRasterizer and the Problem 1 application
    problem2/  CircleFitter, EllipseFitter and the Problem 2 application
    tests/     Console tests for the algorithms

## Build on Windows (Visual Studio)
Make one project per problem, starting from a copy of the supplied skeleton
project so that its GLUT settings are kept.
1. Remove the skeleton's main.cpp, Canvas.cpp and MyCanvas.cpp from the project.
2. Add every .cpp in common/ and in problem1/ (or problem2/). Do not add tests/.
3. C/C++ > General > Additional Include Directories: add common, the problem
   folder, and the folder that contains the skeleton's glut.h.
4. Build for Win32 (the architecture of glut32.lib). Keep glut32.dll next to
   the .exe if your GLUT build needs it.

## Build on Linux
    sudo apt install g++ make freeglut3-dev
    make          # builds circle_raster, best_fit, run_tests
    make test

## Controls
Problem 1: press the left button at the centre, drag to set the radius, release.
A new drag resets the grid. ESC quits.

Problem 2: click to toggle a point. G = best-fit circle, E = best-fit ellipse
(extra credit), C = clear. ESC quits.

## Design
* Scene is the interface between window events and an application, so the
  applications contain no window-system code.
* Grid owns the lattice, selection state and canvas/grid-space conversion.
* The rasterizer and fitters are pure functions with no OpenGL dependency,
  which makes them testable from the console.
* The canvas is a fixed 640x640 logical square, letterboxed on resize.
* GLUT callbacks have no user-data argument, so GlutHost.cpp holds one private
  (file-local) state struct.
  ## Build on Windows (MSYS2 UCRT64)
    pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut
    .\build.bat 1    (Problem 1)
    .\build.bat 2    (Problem 2)
Tested on Windows and Linux.

## Testing
tests/tests.cpp checks 100,000 random circles (each selected point within half
a cell of the circle; all points form one 8-connected ring), circle fitting
including degenerate input, and 10,000 random exact ellipses.
Developed and tested on Linux with g++ and freeglut.

## Known limitations
* Parts of a circle outside the grid select no points.
* For data far from any ellipse the direct fit can give a surprising shape:
  it minimises algebraic, not geometric, error.
