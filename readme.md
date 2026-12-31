# ZIXEL

**A 2D platformer made of tiles: run and jump over hills that are new for every seed.**

![Language: C](https://img.shields.io/badge/Language-C-555555?style=flat-square&logo=c&logoColor=white)
[![Engine: Zox](https://img.shields.io/badge/Engine-Zox-7B2CBF?style=flat-square)](https://github.com/deus0/zox)
[![ECS: Flecs](https://img.shields.io/badge/ECS-Flecs-168AAD?style=flat-square)](https://github.com/SanderMertens/flecs)
[![License: GPL](https://img.shields.io/badge/License-GPL-6A994E?style=flat-square)](license)
[![Build](https://img.shields.io/github/actions/workflow/status/deus0/zixel/build.yml?branch=master&style=flat-square&label=build&logo=github)](https://github.com/deus0/zixel/actions/workflows/build.yml)

[**Download**](#download) · [Play](#play) · [Build](#build-from-source) · [Layout](#layout)

![The player leaping out of a pool of water, hills and clouds behind](img/hills.png)

Zixel is young. There are endless hills of grass, sand and snow to walk and jump over, with clay, moss, slate, crystal and old brick walls in the ground, and water to swim in where it's low. More hills stand far behind under drifting clouds. Folk live all along them, walk up to one and they talk. Digging is still to come.

## Download

The newest build of each platform is on the [releases](https://github.com/deus0/zixel/releases) page: Linux, Windows, Android and web.

## Play

| Key | Does |
| :--- | :--- |
| A, D | walk |
| Shift | run |
| Space | jump, a little over three tiles high; in water, swim up and leap out |

## Build from Source

```bash
git clone https://github.com/deus0/zixel
cd zixel
make run
```

- Linux needs git, make, gcc, cmake and what `bash zox/bsh/deps.sh` lists (apt's names); on Windows use git bash
- The first run gets the engine, its [submodule](https://git-scm.com/docs/git-submodule), and what that builds with

| Command | Does |
| :--- | :--- |
| `make run` | builds it and starts it |
| `make dev` | builds it for debugging |
| `make test` | runs its tests |
| `make package` | makes a zip in `zox/zip/` |

## Layout

| Folder | Holds |
| :--- | :--- |
| `src/` | zixel: its tiles, its hills, its tests, its icons |
| `zox/` | the engine, at the commit zixel was tested with |

Its code is small, a good one to start your own from: [how to make a game](https://github.com/deus0/zox/blob/master/doc/howto/game.md).

## License

Free and open source under the GPL, as the engine is ([license](license)).
