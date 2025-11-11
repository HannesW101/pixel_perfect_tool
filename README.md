# Pixel Perfect Tool

Pixel Perfect Tool is a lightweight desktop utility built with **SFML 3.0.2** for inspecting and selecting pixel-perfect frame coordinates from sprite sheets.  
It is designed for 2D game developers and artists who need precise texture rectangle data for animations.

---

## Overview

The tool loads a given sprite sheet image, displays it, and allows interactive frame selection using the keyboard.  
It provides both a scaled preview of the entire sheet and a zoomed-in display of the currently selected frame.  
Developers can adjust the selection in real time and print the corresponding `sf::IntRect` code snippet directly to the console.

---

## Features

- Displays the full sprite sheet and a zoomed preview of the selected frame.
- Fine-grained pixel-by-pixel or fast multi-pixel frame adjustments.
- Real-time coordinate feedback in the console.
- Ready-to-copy C++ code output for `sf::IntRect` definitions.
- Automatically scales the display for visibility.
- Cross-platform (Windows, Linux, macOS) via SFML.

---

## Build Instructions

### Prerequisites

- CMake 3.16 or higher  
- C++20 compliant compiler (tested with GCC and MSVC)  
- Git (required for automatic SFML fetching)  

### Steps

```bash
# Clone the repository
git clone https://github.com/HannesW101/pixel_perfect_tool.git
cd pixel_perfect_tool

# Configure and build
cmake -B build -S .
cmake --build build
````

CMake will automatically download and build **SFML 3.0.2** if it is not found on your system.

---

## Usage

Run the built executable. The tool will open a window and attempt to load `example.png` from the project directory.
You can replace this file with your own sprite sheet, or modify the `FILE_PATH` constant in `main.cpp` to point to a different image.

---

## Controls

| Key           | Description                                           |
| ------------- | ----------------------------------------------------- |
| Arrow Keys    | Move selection by 1 pixel                             |
| W, A, S, D    | Move selection by 4 pixels                            |
| Q / E         | Decrease / increase frame width by 1 pixel            |
| Z / C         | Decrease / increase frame height by 1 pixel           |
| Shift + Q / E | Decrease / increase frame width by 4 pixels           |
| Shift + Z / C | Decrease / increase frame height by 4 pixels          |
| R             | Reset frame to position (0, 0) and size 16x16         |
| P             | Print current frame coordinates and SFML code snippet |
| Escape        | Exit the program                                      |

---

## Example Output

When pressing **P**, the console prints:

```
=== CURRENT COORDINATES ===
Position: 48, 32
Size: 16x16

For your code use:
const int frameWidth = 16;
const int frameHeight = 16;
// First frame at pixel (48, 32)
sprite.setTextureRect(sf::IntRect({48, 32}, {16, 16}));
```

---

## Project Structure

```
pixel_perfect_tool/
├── CMakeLists.txt
├── main.cpp
├── example.png
└── README.md
```

---

## Technical Details

* Language: C++20
* Framework: SFML 3.0.2
* Build System: CMake
* Dependencies: None beyond SFML (auto-fetched if missing)

The project uses CMake’s `FetchContent` to automatically download SFML if it is not found on the system.

---

## License

This project is licensed under the MIT License.
You are free to use, modify, and distribute this software with attribution.

---

## Author

**Hannes Wagenaar**
