# Vendored Dependencies

Dependencies are committed directly to this repository so builds do not
require downloading third-party source code.

## GLFW

- Version: 3.5.1
- Upstream: https://github.com/glfw/glfw
- Source: official release archive:
  https://github.com/glfw/glfw/releases/download/3.5.1/glfw-3.5.1.zip
- SHA-256: `ea79bc5feffc254c87291980c2d0bce9acebb68c4983b79f961dcd2cb8a611a0`
- License: zlib/libpng (see `glfw/COPYING.txt`)
- Local modifications: none.
- Platform note: Craft explicitly selects GLFW's X11 backend because the
  bundled GLEW implementation uses GLX for OpenGL initialization. GLFW is
  built with both X11 and Wayland support.

## GLEW

- Version: 2.3.1
- Upstream: https://github.com/nigels-com/glew
- Source: https://downloads.sourceforge.net/project/glew/glew/2.3.1/glew-2.3.1.tgz
- License: see `glew/LICENSE.txt`
- Contents: upstream headers and source files required by Craft.
- Local modifications: none.

Archive SHA-256:
`b64790f94b926acd7e8f84c5d6000a86cb43967bd1e688b03089079799c9e889`

## LodePNG

- Version: 20261102
- Upstream: https://github.com/lvandeve/lodepng
- Source: upstream `master` snapshot.
- License: zlib-style license (see `lodepng/LICENSE`)
- Local modification:
  - `lodepng.cpp` is supplied as `lodepng.c`, following the upstream
    documentation that permits using the implementation as C.

Archive SHA-256:
`c773bc1dd7e158374818aa8a2162cba1c642ba341a13e44c8bad924814f0173f`

## Noise

- Origin: https://github.com/caseman/noise
- License: MIT
- Contents: Craft-specific C adaptation.
- Local modifications: existing Craft adaptations retained.
- Version: not established.

This implementation is intentionally retained to avoid unintentionally
changing world-generation behavior.

## SQLite

- Version: 3.54.1
- Upstream: https://www.sqlite.org/
- Source: official SQLite amalgamation, `3540100`
- License: public domain.
- Contents: `sqlite3.c`, `sqlite3.h`, and `sqlite3ext.h`.
- Local modifications: none.

Archive SHA-256:
`0a9c8e34352dad46006aa82836d5383bff9dc6bc9ce5a60553c05aa30e6ad1f9`

Archive SHA3-256:
`92281c86e2957f9b9305890f9ac04204caa7b677cc868dc326d942689df28e30`

## TinyCThread

- Version: 1.2 (unreleased upstream snapshot)
- Upstream: https://github.com/tinycthread/tinycthread
- Commit: `6957fc8383d6c7db25b60b8c849b29caab1caaee`
- Commit date: 2016-09-30
- License: see `tinycthread/README.txt`
- Local modifications: none.

Archive SHA-256:
`7068d21ddffaab68eea6d41a39ea8b6597984ef2436eee3d4bcf664ec67528f9`
