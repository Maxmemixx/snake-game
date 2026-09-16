# Snake

The classic game Snake game built using C++ and SFML.

## Controls

- W = Move up
- A = Move left
- S = Move down
- D = Move right
- P = Pause / resume
- Escape = Close the game

Use the mouse to interact with menu buttons.

## Requirements

- Windows
- Visual Studio including desktop development with C++ workload
- CMake 3.20 or newer
- Git

The project uses SFML 2.6.1 which is downloaded and built automatically through CMake. No manually maintained SFML folder is required.

## Getting Started

### 1. Clone the repository

```bash
git clone https://github.com/Maxmemixx/snake-game.git
cd snake-game
```

### 2. Open the project

1. Open Visual Studio.
2. Select "Open a local folder".
3. Choose the cloned project directory.
4. Visual Studio will detect the CMakeLists.txt file.

### 3. Configure and build

Visual Studio will configure the CMake project automatically.

During the first configuration, CMake downloads SFML 2.6.1. 

Build the `snake` target using Build -> Build All

### 4. Run the game

Select the `snake` executable and use either:

- Debug -> Start Without Debugging
- Debug -> Start Debugging

The build process copies the required assets and SFML runtime DLLs next to the executable.

## Technologies

- C++17
- SFML 2.6.1
- CMake

## CMake and SFML

SFML is managed through CMake's FetchContent feature.

This provides the following benefits:

- No manual SFML installation is required.
- SFML is downloaded during configuration.
- SFML is built as part of the project.
- Required runtime DLLs are copied automatically on Windows.

## Troubleshooting

### Missing executable target

Run the `snake` CMake target rather than an individual source file such as `main.cpp`.
