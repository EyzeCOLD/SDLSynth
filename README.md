# SDL Synth

_This README is in large part AI-slop, but I have denoted things I haven't been able to verify myself._

A simple polyphonic synthesizer built with SDL3. Play notes using your keyboard.

## Requirements

- [CMake](https://cmake.org/) 3.10 or newer
- A C compiler (GCC, Clang, or MSVC)
- Git

SDL3 is downloaded and built automatically — you do not need to install it yourself.

## Building

Clone the repository and build:

```sh
git clone https://github.com/yourname/sdl-synth.git
cd sdl-synth
cmake --preset release
cmake --build build/release
```

The compiled binary will be in the `build/release/` directory.

### Windows

Run the commands above in a Developer Command Prompt (for MSVC) or any terminal with MinGW/Clang on your PATH. No additional dependencies needed, "just" a C compiler (that CMake understands).

### macOS

*⚠️ I haven't had a chance to test this*

Xcode Command Line Tools are required for the compiler and Git. Install them with:

```sh
xcode-select --install
```

CMake can be installed via [Homebrew](https://brew.sh/):

```sh
brew install cmake
```

### Linux

You'll need a compiler and CMake from your package manager. On Debian/Ubuntu:

```sh
sudo apt install build-essential cmake git
```

On Fedora:

```sh
sudo dnf install gcc cmake git
```

SDL's dependencies (X11/Wayland, ALSA/PulseAudio etc.) are part of any standard desktop install and should already be present.

## Controls

Keys follow a piano layout across two rows:

![keybinds](piano_keybinds.svg "Keybinds follow the piano pattern")

You can use V and B to go up and down an octave.

Press **Escape** to quit.

### New Waveforms! 🔥🔥

|Key | Wave     |
|----|----------|
| 1  | Sine     |
| 2  | Square   |
| 3  | Sawtooth |
| 4  | Triangle |

