<p align = "center">
 <img width="327" height="335" alt="logo bg removed" src="https://github.com/user-attachments/assets/8fbe55bd-79db-4357-82aa-8d9c23b151be" />
</p>


<p align="center">
  <img src="https://img.shields.io/badge/Mappers-7-00bfff?style=for-the-badge" />
 <img src="https://img.shields.io/badge/Boot_Compatibility-83%25-ff8800?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Tested_ROMs-148-239120?style=for-the-badge" />
</p>

# NEScape

# What is an emulator?

Emulator is a software that mimics the real hardware.This repository is example of an emulator based on a legacy 8-bit console manufactured in 1983 called **Nintendo Entertainment System(NES)**,also known as **Famicom**, in which development,various companies worked,mainly Nintendo.Like other emulators,this emulator won't be 100% accurate as a real console.In theory, the goal accuracy of this emulator is around *65% if we do not include the pirated and homebrew aspects of this console.With this emulator in theory,you should be able to play around *70% of commercial titles when I release the full emulator demo.
The best comparison to this emulator could be the earliest versions of FCEUX or Nestopia emulators.

**Estimate of the current compatiblity is 83% boot of the commercial titles which means it is well over the first compatiblity goal*

# What are the components of the NES?

**Ricoh A6502 CPU** - the variation of MOS 6502 CPU processor where the decimal(D) flag is ignored.The CPU has 151 official opcodes,3 main registers(Accumulator `A`,`X`,`Y`),program counter,stack,addressable program memory etc.

**Address Bus** - plate where all components are wired.It is used for comumnication between all components of the NES using hexadecimal address going up to 16-bit integers.

**Ricoh 2CO2 NTSC/PAL** - Pixel processing unit(primitive graphics card) used for displaying and processing pixels.Depending on the region of the world,it has either NTSC port for NTSC TVs or PAL one. Its 3x faster than CPU and timing sensitive with many quirks.

**APU** - Audio processing unit that uses 5 channels that process audio samples that get passed to the TV so it can make a sound.The audio channels:Pulse 1+2, Triangle, Noise, DMC;

**Cartridge slot** - Inside of it it has the reader for the external cartridge and mappers.It reads the raw binary,uses the external Work Ram if exists and it can have 300+ mappers.Mappers are used for mapping the memory,memory mirrors and layouts of the game cuz of the small RAM of the NES.

**2KB RAM memory**

**4KB VRAM memory**

# Comparison to a real NES console

## NES vs NES-Emulator Components

| Component         | Real NES                        | NEScape                     |
|------------------|---------------------------------|---------------------------------|
| CPU               | Ricoh 2A03, 151 official opcodes (D flag ignored) | 151 official opcodes implemented |
| PPU (Graphics)    | 100% accurate, full NTSC/PAL quirks | ~75% accuracy goal, will handle most graphics but skips minor timing quirks |
| APU (Audio)       | 5 channels (Pulse 1+2, Triangle, Noise, DMC) + Audio Filter | All 5 channels,presented by SDL and high and low pass filter |
| RAM               | 2 KB internal                            | 2 KB virtual                          |
| VRAM              | 4 KB internal                           | 4 KB virtual                           |
| Cartridge Slot    | Supports 300+ mappers           | Supports main mappers, limited subset(NROM,CNROM,UXROM,MMC1,MMC3),AxROM,Color Dreams |
| Controllers       | 2 standard controllers + optional accessories (Zapper, etc.) | Controls will be mapped to keyboard and modern controller

# Early development

In the mid-July 2026,NEScape finally came to life and showed some graphics.It was an early test ROM with basic graphical output that was far from perfect but it was a huge milestone towards development.


<img width="775" height="748" alt="image" src="https://github.com/user-attachments/assets/93118d2e-ed6a-479c-ac6b-163cd8a9323a" />

<img width="782" height="753" alt="image" src="https://github.com/user-attachments/assets/735fd7a1-4de0-42ba-86af-f75cb7bd8e6f" />

# Current state of development
These are the latest screenshots of emulator running famous NES games.

<p align = "center">
 
<img src="img/contra.png" width="600">


<img src="img/duck%20hunt.png" width="600">


<img src="img/kirby.png" width="600">


<img src="img/LoZ.png" width="600">


<img src="img/silent%20assault.png" width="600">


<img src="img/skate%20or%20die.png" width="600">


<img src="img/super%20mario.png" width="600">


<img src="img/wizards%20and%20warriors.png" width="600">

</p>

**NOTE:** This is not a production-ready software and it is still in early access phase.Expect bugs,inaccurate behaviour and compatiblity issues. This software is made purely for educational purpose so I can improve my programming skills.

## How to play

### Early access/Pre-releases

1. Clone this repository
2. Go the the **cartridge** folder
3. Put your ROM inside of the root of the cartridge folder
4. Double click the nescape.exe 
5. Enjoy!

### 1.0.0+ releases

WIP

### Controls(Keyboard only)

| Action | Player 1 | Player 2 |
|:---|:---:|:---:|
| **A** | `J` | `I` |
| **B** | `K` | `O` |
| **Select** | `Left Shift` | `Right Shift` |
| **Start** | `Return` | `Backspace` |
| **Up** | `W` | `↑` |
| **Down** | `S` | `↓` |
| **Left** | `A` | `←` |
| **Right** | `D` | `→` |
| **Zapper** | `Left Click` | `Left Click` |

## Build

This project is built with g++ (MinGW-w64) and links SDL2 and SDL2_image statically(for the 0.5.0,planned to ditch SDL_Image for better optimization), so the finished nescape.exe runs without any DLLs.

### Windows

For the build you need:

- Windows 10/11 64-bit
- MSYS2(provides MinGW-w64,g++, pkg-config and the SDL2 libraries)
- Git(optional,only if you clone the repo)

After you install necessary software,run:

```bash
pacman -Syu
```

If it asks you to close the terminal,close it,reopen **MSYS2 UCRT64**,and run it once more.Then install everything the emulator needs:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc \
                   mingw-w64-ucrt-x86_64-pkgconf \
                   mingw-w64-ucrt-x86_64-SDL2 \
                   mingw-w64-ucrt-x86_64-SDL2_image
```

Clone the repo if not already:

```bash
git clone https://github.com/Sega123-dev/NEScape---an-emulator-project.git
cd NES-Emulator
```

And finally,build the emulator:

```bash
g++ -O2 $(find src -name "*.cpp") extern/ini.c img/logo.res $(pkg-config --cflags --static sdl2 SDL2_image) $(pkg-config --libs --static sdl2 SDL2_image) -static -s -o nescape.exe
```

Run the .exe:

```bash
./nescape.exe
```
or double-click on the executable.

### Optional: Rebuild the icon

`img/logo.res` is already included.You only need to rebuild it if you change the icon.It is compiled from an `.rc` file that points to your `.ico`:

```bash
windres img/logo.rc -O coff -o img/logo.res
```

where `img/logo.rc` contains:

```rc
IDI_ICON1 ICON "logo.ico"
```

If the icon does not update in File Explorer after a rebuild,that is the Windows icon cache.Copy the exe to another folder or restart Explorer.

### Debug build

For debugging with gdb,add `-g` and drop `-O2` and `-s`:

```bash
g++ -g $(find src -name "*.cpp") extern/ini.c img/logo.res $(pkg-config --cflags --static sdl2 SDL2_image) $(pkg-config --libs --static sdl2 SDL2_image) -static -o nescape.exe
```

### Hiding the console window

Add `-mwindows` to the build command to stop the black console window from appearing alongside the app.You will no longer see console output.

### Linux and MacOS is not supported yet.

## Goals for the future

I am happy to announce that this emulator is done at it's core but still it is not qualified yet for a full release.For a full 1.0.0 version,i need to implement:
- Accurate CPU timing and sprite zero hit corrections
- Finish the configuration,as it is a bare file with controller functionality only
- Optimize the audio,as it currently uses the expensive erase() ,slowing emulation in some cases
- Proper User Interface,which supports loading previous games without touching the bare .nes files
- Save states,as currently save states or battery-backed saving is not yet supported
- Proper database of all games that this emulator can run
- Rewrite of architecture of specific parts to hit better accuracy of this legacy hardware
- Corrections in terms of AxROM mapper issue 
- Full support of Zapper,so we can further support Duck Hunt specifically

## Finished

- Implemented a ring buffer with better accuracy and audio quality

After the implementation of needed features and correction of the emulator to match the hardware closer,for future versions I will implement a series of compentent features that could push this software into a territory of serious products:
- Website where people interested in this type of software can browse the supported database,hardware documentation and be able to properly download this product.
- I will write a proper documentation which will cover this specific emulator and explain it how it works at it's core
- Push the commercial game support to at least 95%
- Invest serious time into developing a proper ecosystem of development tools and monitoring features regarding the work of this emulator
- Support for controllers like Dualshock and others.

## Used technologies
This emulator is developed or it will be developed with these specific technologies:

[![C#](https://img.shields.io/badge/C%23-239120?style=for-the-badge&logo=csharp&logoColor=white)](https://learn.microsoft.com/en-us/dotnet/csharp/)
[![Qt](https://img.shields.io/badge/Qt-512BD4?style=for-the-badge&logo=windows&logoColor=white)](https://qt.io/)
[![CMake](https://img.shields.io/badge/CMake-064F8C?style=for-the-badge&logo=cmake&logoColor=white)](https://cmake.org/)
[![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![inih](https://img.shields.io/badge/inih-555555?style=for-the-badge&logo=files&logoColor=white)](https://github.com/benhoyt/inih)
[![SDL2](https://img.shields.io/badge/SDL2-1D8DB0?style=for-the-badge&logo=sdl&logoColor=white)](https://www.libsdl.org/)

*The emulator development is not limited to these technologies and the badges can be changed in the future*

## ROM support
Rough estimate is 83% of commercial games that will boot at least,but current estimate of the playable games is yet to be discovered.When the full release come,please check the database that will cover the entire support.

## Operating system support
**NEScape** currently is supported only on **Windows** and will probably stay on it for quite some time if I stay the only contributor.I am planning the support on **Linux** and **WebAssembly** but it is not one of the primary goals,especially not for a full release.

## Resources
I used various resources during the development,but these were the most used ones:

[nesdev.org](https://www.nesdev.org/wiki/Nesdev_Wiki) - they have a great documentation and resources,helped me understand the NES hardware.

[masswerk.at](https://masswerk.at/6502/6502_instruction_set.html) - website related to old hardware and emulators,their documentation of 6502 instruction set really helped me.

[SimpleNES emulator](https://github.com/amhndu/SimpleNES/tree/master) - this repo really saved me when i wasn't sure of exact behaviour of the mappers,it is worth checking out this repository.Special thanks to contributors and the repo owner!

[nescartdb.com](https://nescartdb.com/) - great website to look for games,as they are divided into mapper categories,which made it easy to manage games.
