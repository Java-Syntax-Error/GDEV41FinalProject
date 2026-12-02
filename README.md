# GDEV41FinalProject

# Blackout Bungalow — Run Instructions

Raylib: Included locally in the 'raylib/' directory ('raylib/include' and 'raylib/lib').
EnTT (Entity Component System): Included as a single-header library (entt.hpp') in the project root directory. No separate linking or installation is required for E'nTT.

## How to Compile

Open a terminal in the project root folder (where 'Main.cpp' and 'entt.hpp' are located) and run:

```bash
g++ Main.cpp -o out -I raylib/ -L raylib/ -lraylib -lopengl32 -lgdi32 -lwinmm
```
## How to Run

```bash
./out
```