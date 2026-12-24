# Dune LEGO-Style Action-Adventure: Vertical Slice Design

Status: draft. Private, non-commercial prototype. Dune is copyrighted (Herbert estate and film rights holders). Do not publish or sell without clearing rights, and do not use LEGO trademarks.

## Decisions
- Engine: Unreal Engine 5.9 (project `MyProject`).
- Tech: C++ core for gameplay systems, Blueprints for content and tuning.
- Scope: vertical slice. Single player for now; split-screen co-op later.
- Story: Dune-faithful (Herbert's names, places, events).
- Visuals: realistic desert environments where walls and props break into brick pieces.
- Hub: Arrakeen.

## Slice contents
1. **Hub (Arrakeen):** one city block with interactive structures, a stud-collection area, and the entrance to the level.
2. **Level:** one puzzle-gated area that uses brick destruction to open a path.
3. **Playable characters (two):**
   - Fremen warrior: fast melee, can break brick walls with a strike.
   - Bene Gesserit acolyte: can use Voice-style interactions to open or move objects.
   - Switch between them to solve puzzles (LEGO-style character switching).
4. **Mechanics:**
   - Brick destruction: breakable props split into brick actors that drop studs.
   - Stud collection: studs add to a persistent currency.
   - One puzzle: a character-specific switch that opens a gate.

## Build order
1. Create a `Source` module and a base character class with switching.
2. Brick destruction component (Chaos destruction or a simpler fracture for the slice).
3. Stud pickup actor and a currency counter.
4. Build the test level via MCP, then place the hub and the puzzle area.
5. Verify in PIE: switching works, walls break, studs are collected, puzzle opens the gate.

## Open items
- Chaos destruction vs. a lighter fracture system for the slice.
- Final art: placeholder meshes for the slice, real assets later.
