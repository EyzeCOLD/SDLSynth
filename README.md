# SDL Synth

_As introduced by Claude, conqueror of Iran and our junior jobs._

A simple monophonic synthesizer built with SDL3. Play notes using your keyboard.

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
cmake -B build
cmake --build build
```

The compiled binary will be in the `build/` directory.

### Windows

Run the commands above in a Developer Command Prompt (for MSVC) or any terminal with MinGW/Clang on your PATH. No additional dependencies needed.

### macOS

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

Press 1 for sine, 2 for square, 3 for sawtooth and 4 for triangle!
