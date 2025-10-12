# MPC-3D

**Media Player Classic - 3D Edition**

A fork of [MPC-BE](https://github.com/Aleksoid1978/MPC-BE) with enhanced Side-by-Side (SBS) 3D stereoscopic video playback support.

---

## What is MPC-3D?

MPC-3D is a free and open-source audio and video player for Windows, based on MPC-BE. While MPC-BE already includes excellent 3D stereo support (Over/Under, Row Interleaved, etc.), this fork adds **Side-by-Side (SBS) 3D modes** - essential for playing 3D Blu-ray content on autostereoscopic displays like the Samsung Odyssey 3D.

## Key Enhancements

### Side-by-Side 3D Support
- **Side-by-Side (SBS)** - Standard left/right eye arrangement
- **Side-by-Side Swapped** - Reversed left/right for different 3D formats
- Accessible via `View → Stereo 3D Mode` menu

### Optimized Fullscreen 3D Experience
- **Auto-hide UI elements** - Toolbar and status bar automatically hide in SBS fullscreen mode for unobstructed 3D viewing
- **Window management** - Keeps window topmost to maintain 3D detection on autostereoscopic displays
- **Improved mouse controls** - Single-click pauses/plays instead of exiting fullscreen

### Perfect for:
- 3D Blu-ray playback
- Autostereoscopic displays (Samsung Odyssey 3D, Looking Glass, etc.)
- VR headset video playback
- Any Side-by-Side 3D video content

## System Requirements

- Windows 7, 8, 8.1, 10, 11 (32-bit/64-bit)
- SSE2 capable CPU
- For 3D playback: Compatible 3D display or VR headset

## Installation

Download the latest release from the [Releases](https://github.com/johnbeere/MPC-3D/releases) page.

## Usage

1. Open your 3D video file (typically 3D Blu-ray rips in SBS format)
2. Go to `View → Stereo 3D Mode`
3. Select `Side by Side` or `Side by Side (Swapped)`
4. Enter fullscreen mode (F11 or View → Fullscreen)
5. Enjoy your 3D content!

## Building from Source

See [Compilation.txt](docs/Compilation.txt) for detailed build instructions.

**Quick start:**
```batch
# Update submodules
git submodule update --init --recursive

# Build (requires Visual Studio 2019/2022)
build.bat
```

## What's Different from MPC-BE?

MPC-BE already includes 90% of what's needed for 3D video playback. MPC-3D simply adds:

- Side-by-Side (SBS) stereoscopic modes (both normal and swapped)
- UI optimizations for fullscreen 3D viewing
- Better window behavior for autostereoscopic display detection

**If you don't need Side-by-Side 3D support, use the original [MPC-BE](https://github.com/Aleksoid1978/MPC-BE)** - it's actively maintained and has all the other 3D modes (Over/Under, Row Interleaved, etc.).

## Credits

- **Original MPC-BE project**: [Aleksoid1978/MPC-BE](https://github.com/Aleksoid1978/MPC-BE)
- **Original MPC-HC project**: Gabest and Casimir666
- See [Authors.txt](docs/Authors.txt) for complete contributor list

## License

MPC-3D is licensed under GPLv3 - see [COPYING.txt](COPYING.txt) for details.

This project uses the same third-party libraries as MPC-BE. See [docs/README.md](docs/README.md) for the complete list.

## Support

- For general MPC-BE features and issues: See [MPC-BE project](https://github.com/Aleksoid1978/MPC-BE)
- For SBS 3D specific issues: [Open an issue](https://github.com/johnbeere/MPC-3D/issues)

---

**Note**: This is a community fork focused on adding SBS 3D support. For all other features, bug fixes, and updates, the original MPC-BE project is the authoritative source.
