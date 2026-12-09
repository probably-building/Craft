# Craft

Craft is an infinite voxel world which aims to become a game at some point.

---
## Screenshot

![Screenshot](Screenshot.png)

---
## Features

- Multiple biomes (Desert, Rainforest, Taiga, Temperate)
- Several blocks and plants (stone, vines, dirt, flowers, wood, glass, sand, tall grass and more)
- Clouds that don’t yet move
- Day/night cycles
- Changes persist
- Lightweight (runs fast with low resource consumption)
- Multiplayer (if you host a server)
- Cross-platform (Windows, macOS, Linux)

---
## Getting Started

Refer to the [build instructions](Build.md) to build Craft from source. I haven't released any binary builds yet.

---
## Controls

- `WASD` to move forward, left, backward, right.
- Space to jump.
- Left Click to destroy a block.
- Right Click or Cmd + Left Click to create a block.
- Ctrl + Right Click to toggle a block as a light source.
- `1`–`9` to select the block type to create.
- `E` to cycle through the block types.
- Tab to toggle between walking and flying.
- `Z` to zoom.
- `F` to show the scene in orthographic mode.
- `O` to observe players in the main view.
- `P` to observe players in the picture-in-picture view.
- `T` to type text into chat.
- Forward slash (`/`) to enter a command.
- Backquote (`\``) to write text on any block (signs).
- Arrow keys emulate mouse movement.
- Enter emulates mouse click.

---
## Commands

Not sure how many of these work. I might get time to improve this at some point.

- `/goto [NAME]` — Teleport to another user. If NAME is unspecified, a random user is chosen.
- `/list` — Display a list of connected users.
- `/login NAME` — Switch to another registered username. The login server will be re-contacted. The username is case-sensitive.
- `/logout` — Unauthenticate and become a guest user. Automatic logins will not occur again until the /login command is re-issued.
- `/offline [FILE]` — Switch to offline mode. FILE specifies the save file to use and defaults to "craft".
- `/online HOST [PORT]` — Connect to the specified server.
- `/pq P Q` — Teleport to the specified chunk.
- `/spawn` — Teleport back to the spawn point.

---
## Notes

Craft is not intended to be a Minecraft clone. It is simply an experiment to teach me more about C and programming in general.

---
## Where to go from here

- [What's Changed](CHANGELOG.md) — recent changes and history
- [Ideas](Roadmap.md) — planned features
- [Building Craft](Build.md) — prerequisites and instructions for building
- [Getting Involved](CONTRIBUTING.md) — how to help, even if you're new
- [Legal](Legal.md) — how Mendelo can be used and shared
