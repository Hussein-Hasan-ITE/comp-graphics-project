# Underwater World — Computer Graphics Project 2026–2027

Legacy OpenGL + GLFW, C++17, CMake. Five members, four zones.

### Controls

| Key | Action |
|---|---|
| Mouse | Look around (Tab frees/captures the mouse) |
| W A S D | Move (in Orbit mode: pan) |
| Space / Left Ctrl | Up / down |
| Left Shift | Move 3× faster |
| 1 / 2 / 3 | Free roam / Orbit / Driver's seat |
| Scroll | Zoom (Orbit) |
| E | Interact with the zone you are standing in |
| F3 | Toggle debug view (grid, axes, zone outlines, red collision boxes) |
| Esc | Quit |

The window title shows the camera mode, current zone and position.

## Who will do what

| Member | Main work | Also owns |
|---|---|---|
| **Hussein** | Core engine: window, camera (3 modes), input, collision, shared shapes, texture loader, lighting setup, merging, final report and video | `src/core`, `CMakeLists.txt`, `third_party` |
| **Baraa** | Zone 1 | Seabed terrain outside the zones (rocks, sand, trenches): `src/world/Seabed` |
| **Yousef** | Zone 2 | Underwater atmosphere: water color, fog, light rays, bubbles: `src/world/Environment` |
| **Obada** | Zone 3 | Sounds that change by zone (extra requirement) |
| **Haidar** | Zone 4 | Rocket launch pad + rocket on a sine-wave path; the drivable vehicle (Driver's seat) |

### What each zone will be

| Zone | Option 2: fantasy town |
|---|---|
| zone1 |  Houses (pineapple house, rock house); one with full interior |
| zone2 |  Restaurant + square (kitchen, tables, cashier) |
| zone3  | Amusement park and coral reef (water rides) |
| zone4  | Harbor with moving boats + rocket |

