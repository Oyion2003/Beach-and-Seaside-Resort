# A Day at Cox's Bazar - A Bangladeshi Coastal Adventure
Computer Graphics - Group 9 - Topic 16 - C++ / OpenGL / FreeGLUT - 2D interactive cartoon

Six connected scenes: **Journey -> Arrival -> Fishing -> Food -> Beach activities -> Sunset**.
Everything is drawn with OpenGL primitives (circles, rectangles, polygons, lines) - no image files needed.

## Build and run (Windows, Code::Blocks + MinGW-w64)
1. Install **freeglut** for MinGW-w64.
   - MSYS2: `pacman -S mingw-w64-x86_64-freeglut` (headers/libs land in the compiler folders automatically), **or**
   - download the MinGW freeglut package and copy `include/GL`, `lib/*.a` into your MinGW `include` / `lib` folders.
2. Open `BeachResort.cbp` in Code::Blocks -> **Build and run** (F9).
3. If the program says `freeglut.dll not found`, copy `freeglut.dll` next to the `.exe`.

Without the IDE: double-click `build_windows.bat` (needs `g++` on PATH).
Linux/macOS-style shell: `make && ./BeachResort` (needs `freeglut3-dev`).

If the window fails to open on an old graphics driver, set `#define USE_MSAA 0` in `include/common.h`.

## Windows + macOS compatibility (Solution 4 of the GLUT header report)
`compatibility/GLUT/glut.h` and `compatibility/GL/glut.h` both forward to `<GL/freeglut.h>`.
Because `compatibility/` is on the include path (CMake, Makefile, Code::Blocks and `build_windows.bat` all add it),
any of these lines compile on every system, with **no change to the .cpp files**:

    #include <GLUT/glut.h>     // macOS style
    #include <GL/glut.h>       // Windows/Linux style
    #include <GL/freeglut.h>   // FreeGLUT style

Everyone must install **FreeGLUT** (it is the common implementation):
| OS | Install | Build |
|---|---|---|
| Windows | `pacman -S mingw-w64-x86_64-freeglut` (MSYS2) | Code::Blocks `BeachResort.cbp`, or `build_windows.bat`, or CMake |
| macOS | `brew install freeglut` (also needs XQuartz: `brew install --cask xquartz`) | `make && ./BeachResort`, or `cmake -S . -B build && cmake --build build` |
| Linux | `sudo apt install freeglut3-dev` | `make && ./BeachResort` |

Notes: the header only fixes the *include path*; linking is handled per platform in `CMakeLists.txt` / `Makefile`.
The project uses a few FreeGLUT-only calls (`glutLeaveMainLoop`, multisample option), so do not swap in Apple's native GLUT.
Only legacy OpenGL (`glBegin/glEnd`) is used, which macOS still supports.

## Controls
| Key | Action | | Key | Action |
|---|---|---|---|---|
| `N` / Right arrow | Next scene | | `D` | Daytime mode |
| `B` / Left arrow | Previous scene | | `S` | Sunset mode |
| `R` | Restart the story | | `1`-`6` | Jump to a scene |
| `Space` | Pause / resume | | `Esc` | Exit |

**Mouse:** left-click characters, boats, signs, the food stall, the ball, the dustbin, the sun ... to get an info pop-up.
Extra effects: click the bus to honk, click the beach ball to kick it.

## Code map (matches the member split in the project plan)
| Member | Files |
|---|---|
| 1 | `src/member1/journey.cpp` (scene 1), `arrival.cpp` (scene 2) |
| 2 | `src/member2/beach.cpp` (sky, sun, sea, sand, palms, resort, flag), `fishing.cpp` (scene 3, boats) |
| 3 | `src/member3/food.cpp` (scene 4), `activities.cpp` (scene 5) |
| 4 | `src/member4/sunset.cpp` (scene 6), `interaction.cpp` (keyboard/mouse/info box), `src/scene_manager.cpp` |
| shared | `src/common.cpp` (primitives, text, `drawPerson`), `src/main.cpp` |

## Where the graphics concepts are used (for the report / defense)
- **Primitives:** `GL_QUADS`, `GL_TRIANGLE_FAN`, `GL_TRIANGLES`, `GL_LINES`, `GL_LINE_STRIP`, `GL_QUAD_STRIP`, `GL_POINTS` (`common.cpp`)
- **Translation / rotation / scaling:** `glTranslatef`, `glRotatef`, `glScalef` with `glPushMatrix/glPopMatrix` - walking limbs (`drawPerson`), rotating bus wheels (`journey.cpp`), swaying palm fronds (`beach.cpp`), bobbing boats (`fishing.cpp`), opening bin lid (`activities.cpp`)
- **Animation:** timer callback (`main.cpp`) -> `sceneUpdate` -> time-driven motion: bus + wheels, waves, boats, clouds, birds, smoke, bouncing ball, sunset colour/position blend
- **Blending (transparency):** smoke, glow, shadows, fades
- **Interaction:** `glutKeyboardFunc`, `glutSpecialFunc`, `glutMouseFunc` (`interaction.cpp`)
- **Scene manager:** `scene_manager.cpp`

## Note about the Bangla line
GLUT bitmap fonts cannot draw Bangla letters, so the final line is shown as
"Bangladesh Amar Ohongkar - Bangladesh is my pride" (the meaning of "বাংলাদেশ আমার অহংকার").
To show the real Bangla script, render it to a texture (e.g. with an image editor) and draw it as a textured quad.
