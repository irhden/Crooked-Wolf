# Crooked Wolf

A 2D top-down survival arena game written in C++17 with SFML.
> Early prototype: the game is still in development.

![Gameplay screenshot](docs/screenshot01.png)

![Gameplay screenshot](docs/screenshot02.png)

## About

You play as a hungry wolf in an arena full of sheep. Your satiety keeps dropping, and once it runs out you start losing health. Hunt sheep to stay alive and survive as long as you can. Watch out: sometimes your controls get inverted.

## Axis inversion

From time to time one of the movement axes (W/S or A/D) gets inverted.
An on-screen indicator warns you:

![Inversion indicator](docs/inversion01.png) ![Inversion indicator](docs/inversion02.png)

| Indicator | Meaning                          |
| --------- | -------------------------------- |
| Grey      | The axis works normally          |
| Yellow    | The axis is about to be inverted |
| Red       | The axis is inverted             |

## Statistics

When the game is over, you see your run summary:
- survival time
- sheep eaten
- Dova sheep eaten (a rare one)

## Controls

| Key     | Action |
| ------- | ------ |
| W A S D | Move   |
| Esc     | Pause  |

Run into a sheep to attack it.

## Play

1. Open the [Releases](https://github.com/irhden/Crooked-Wolf/releases) page.
2. Download the zip archive and extract it.
3. Run `CrookedWolf.exe`.

## Build from source

Requirements:
- Windows
- Visual Studio 2022 with the "Desktop development with C++" workload
- CMake 3.21 or newer
- Git

You don't need to install SFML: CMake downloads it on the first configuration.

```
git clone https://github.com/irhden/Crooked-Wolf.git
cd Crooked-Wolf
cmake -S . -B build -A x64
cmake --build build --config Release
```

The game will be in `build/Release`.

## Technical highlights

- **Steering behaviour:** each fleeing sheep scores 16 directions, taking into account the player, walls and other sheep.
- **Portable build:** SFML is fetched by CMake and linked statically.
- **Sheep modifiers:** Tank (big and slow), Small, Fast and Angry (hunts the player). Modifiers can be combined.
- **Extensible sheep hierarchy:** a shared `Sheep` base class and a spawner prepared for new sheep types.
- **State-based animation:** idle, move, attack and death states.
- **UI built from scratch:** HUD, pause and game over screens on top of reusable `Overlay` and `Button` classes.
- **Debug view:** colliders, panic radius and steering scores.

![Debug view: sheep steering](docs/debug01.png)

## Credits

- Art: [Misha](https://t.me/mi1sha0) 
- Built with [SFML](https://www.sfml-dev.org/)

## License

Source code is available under the MIT License. Artwork is **not** included:
all rights reserved. See [LICENSE](LICENSE) for details.