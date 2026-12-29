# dashModeClock

A standalone X11 analog clock screensaver inspired by the
classic "xlockmore -mode clock" which can be integrated with XScreenSaver.

### Copyright (c) 2026 Mahmood Shakir Qasmi

dashModeClock displays multiple analog clocks across the screen,
each with its own size, position, outline color, and fluorescent
12 o'clock marker.

Clock hands follow the local system time, while the clock layout
is periodically randomized to create an ever-changing display.

![dashModeClock Screenshot](images/dashModeClock.png)

FEATURES
--------

- Multiple analog clocks displayed simultaneously.
- Randomized clock positions and sizes.
- Individual clock outline colors.
- Random fluorescent 12 o'clock markers.
- Color-coded hour, minute, and second hands.
- Proportional hand thickness based on clock size.
- Automatic layout regeneration every 15 seconds.
- Lightweight implementation using Xlib.
- No heavyweight graphics frameworks required.

REQUIREMENTS
------------

- Unix-like operating system.
- X11 display server.
- Xlib development headers and libraries.
- C compiler.
- GNU Make.

BUILDING
--------

On Debian / Ubuntu:

    sudo apt install build-essential libx11-dev

On FreeBSD:

    sudo pkg install gmake libX11

Compile:

    make

Run:

    ./dashmodeclock

Clean build files:

    make clean

CONFIGURATION
-------------

The following compile-time constants can be adjusted in
dashmodeclock.c:

    MAX_CLOCKS       Maximum number of clocks (default: 8)
    WINDOW_WIDTH     Initial window width (default: 1920)
    WINDOW_HEIGHT    Initial window height (default: 1080)
    CLOCK_RADIUS     Maximum clock radius (default: 120)
    REFRESH_INTERVAL Layout regeneration interval (default: 15s)
    FRAME_RATE       Rendering frame rate (default: 30 FPS)

COLOR SCHEME
------------

Clock outlines:
    Red, Green, Blue, Yellow, Magenta, Cyan

Clock hands:
    Hour hand:   Red
    Minute hand: Green
    Second hand: Blue

12 o'clock markers:
    Fluorescent Yellow, Green, Magenta, Cyan,
    Orange, and Pink.

XSCREENSAVER INTEGRATION
-----------------------

dashModeClock can be used as an external screensaver hack
with xscreensaver.

The program supports the XSCREENSAVER_WINDOW environment
variable, allowing it to draw directly into a window
created and managed by xscreensaver.

1. Build dashmodeclock:

       make

2. Copy the executable to a suitable location:

       sudo cp dashmodeclock /usr/local/bin/

3. Edit your ~/.xscreensaver configuration file.

   Add dashModeClock to the programs list (use lower case for the filename):

       programs:                                                                     \
           "dashModeClock"  /usr/local/bin/dashmodeclock \n\

4. Restart xscreensaver or reload its configuration.

5. Open the XScreenSaver Settings dialog and select
   "Dash Mode Clock" from the available screensavers.

STANDALONE MODE
---------------

dashModeClock can also be launched directly from a terminal:

       ./dashmodeclock

When XSCREENSAVER_WINDOW is present, dashModeClock uses
the window supplied by xscreensaver.

When running independently, it creates and manages its
own X11 window.

This allows the same executable to work both as a
standalone application and as an xscreensaver hack.

PROJECT BACKGROUND
------------------

Inspired by the classic clock mode found in xlockmore,
dashModeClock is an independent implementation using
straightforward C and Xlib.

The goal is to keep things simple:

    Colorful analog clocks.
    Randomized layouts.
    Lightweight X11 rendering.

Built with C, Xlib, and a little nostalgia for classic
X11 screensavers.

## License

MIT License - please retain original attribution.

---

Enjoy watching dashModeClock
