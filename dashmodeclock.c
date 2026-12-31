/*******************************************************************\
  ######################## MIT License ##########################
  ######### Copyright (c) 2026 Mahmood Shakir Qasmi ###########

  Permission is hereby granted, free of charge, to any person
  obtaining a copy of this software and associated documentation
  files (the "Software"), to deal in the Software without
  restriction, including without limitation the rights to use,
  copy, modify, merge, publish, distribute, sublicense, and/or
  sell copies of the Software, and to permit persons to whom the
  Software is furnished to do so, subject to the following
  conditions:

  The above copyright notice and this permission notice shall be
  included in all copies or substantial portions of the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
  EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
  OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
  NONINFRINGEMENT.

\ ******************************************************************/

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <unistd.h>

#define MAX_CLOCKS 8
#define WINDOW_WIDTH 1920
#define WINDOW_HEIGHT 1080
#define CLOCK_RADIUS 120
#define REFRESH_INTERVAL 15  // Refresh interval in seconds

#define FRAME_RATE 30    // Change this value to 15 for 15 FPS, 30 for 30 FPS
#define FRAME_DURATION (1000000 / FRAME_RATE)  // Duration in microseconds between frames


// Define a structure to store the clock data
typedef struct {
    int x, y;              // Position of the clock
    int radius;            // Clock radius (variable sizes)
    unsigned long color;   // Clock color
    unsigned long dotColor;  // Dot color (unique for each clock)
} Clock;

// Define an array of bright fluorescent colors for the dots
unsigned long fluorescentColors[] = {
    0xFFFF00,  // Yellow
    0x00FF00,  // Green
    0xFF00FF,  // Magenta
    0x00FFFF,  // Cyan
    0xFF5733,  // Bright Orange
    0xFF1493   // Deep Pink
};

// Function to get a random fluorescent color
unsigned long getRandomFluorescentColor(void) {
    int randomIndex = rand() % (sizeof(fluorescentColors) / sizeof(fluorescentColors[0]));
    return fluorescentColors[randomIndex];
}

// Function to check if two clocks overlap
int clocksOverlap(Clock a, Clock b) {
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    int distanceSquared = dx * dx + dy * dy;

    // Minimum required spacing is one radius of `a`
    int minimumDistance = a.radius + b.radius + a.radius;
    return distanceSquared < (minimumDistance * minimumDistance);
}

// Function to check if two clocks have similar sizes
int clockSizeTooSimilar(int radiusA, int radiusB) {
    // Allow a small percentage difference (e.g., 10%) between clock sizes
    int sizeDifference = abs(radiusA - radiusB);
    return sizeDifference < (radiusA * 0.1);  // 10% difference threshold
}

// Draw a clock face at position (cx, cy)
void drawClock(Display *display, Window win, GC gc, int cx, int cy, int radius, time_t now, unsigned long color, unsigned long dotColor) {
    struct tm *localTime = localtime(&now);
    int hours = localTime->tm_hour % 12;
    int minutes = localTime->tm_min;
    int seconds = localTime->tm_sec;

    // Define separate colors for each component
    unsigned long circleColor = color;                       // Clock circle color
    unsigned long hourHandColor = 0xFF0000;                  // Red for hour hand
    unsigned long minuteHandColor = 0x00FF00;                // Green for minute hand
    unsigned long secondHandColor = 0x0000FF;                // Blue for second hand

    // Calculate line thickness based on clock radius
    int lineWidth = radius / 20;  // For example, 1/20th of the radius
    if (lineWidth < 1) lineWidth = 1;  // Ensure minimum line width of 1 pixel

    // Set line width and cap style
    XSetLineAttributes(display, gc, lineWidth, LineSolid, CapRound, JoinRound);

    // Draw the circle outline for the clock
    XSetForeground(display, gc, circleColor);
    XDrawArc(display, win, gc, cx - radius, cy - radius, 2 * radius, 2 * radius, 0, 360 * 64);

    // Draw the small dot at the 12 o'clock mark (inside the circle)
    int dotRadius = lineWidth;  // Make the dot size proportional to line thickness
    int dotX = cx + radius * 0.9 * cos(-M_PI / 2);
    int dotY = cy + radius * 0.9 * sin(-M_PI / 2);

    XSetForeground(display, gc, dotColor);  // Use the preassigned dot color
    XFillArc(display, win, gc, dotX - dotRadius, dotY - dotRadius, 2 * dotRadius, 2 * dotRadius, 0, 360 * 64);

    // Calculate angles for clock hands
    double hourAngle = M_PI / 6.0 * (hours + (minutes / 60.0)) - M_PI / 2.0;
    double minuteAngle = M_PI / 30.0 * minutes - M_PI / 2.0;
    double secondAngle = M_PI / 30.0 * seconds - M_PI / 2.0;

    // Set line width for hands, making each proportionally smaller than the previous
    int hourLineWidth = lineWidth * 2;  // Thickest hand
    int minuteLineWidth = lineWidth * 1.5;
    int secondLineWidth = lineWidth;   // Thinnest hand

    // Draw the hour hand
    XSetLineAttributes(display, gc, hourLineWidth, LineSolid, CapRound, JoinRound);
    XSetForeground(display, gc, hourHandColor);
    XDrawLine(display, win, gc, cx, cy,
              cx + radius * 0.5 * cos(hourAngle), cy + radius * 0.5 * sin(hourAngle));

    // Draw the minute hand
    XSetLineAttributes(display, gc, minuteLineWidth, LineSolid, CapRound, JoinRound);
    XSetForeground(display, gc, minuteHandColor);
    XDrawLine(display, win, gc, cx, cy,
              cx + radius * 0.7 * cos(minuteAngle), cy + radius * 0.7 * sin(minuteAngle));

    // Draw the second hand
    XSetLineAttributes(display, gc, secondLineWidth, LineSolid, CapRound, JoinRound);
    XSetForeground(display, gc, secondHandColor);
    XDrawLine(display, win, gc, cx, cy,
              cx + radius * 0.9 * cos(secondAngle), cy + radius * 0.9 * sin(secondAngle));
}

// Set up the clocks and assign dot colors
void setupClocks(Clock clocks[], int *clockCount, XColor colors[], int maxClocks) {
    *clockCount = 0;
    while (*clockCount < maxClocks) {
        Clock newClock;
        newClock.x = rand() % (WINDOW_WIDTH - 2 * CLOCK_RADIUS) + CLOCK_RADIUS;
        newClock.y = rand() % (WINDOW_HEIGHT - 2 * CLOCK_RADIUS) + CLOCK_RADIUS;
        newClock.radius = rand() % (CLOCK_RADIUS - (CLOCK_RADIUS / 5) + 1) + (CLOCK_RADIUS / 5);
        newClock.color = colors[*clockCount % 6].pixel;

        // Assign a random fluorescent dot color
        newClock.dotColor = getRandomFluorescentColor();

        // Check for overlapping clocks and size similarity
        int overlap = 0;
        for (int i = 0; i < *clockCount; i++) {
            if (clocksOverlap(newClock, clocks[i]) || clockSizeTooSimilar(newClock.radius, clocks[i].radius)) {
                overlap = 1;
                break;
            }
        }

        if (!overlap) {
            clocks[(*clockCount)++] = newClock;
        }
    }
}

int main(void) {
    Display *display;
    Window win;
    int screen;
    GC gc;
    Colormap colormap;
    XColor colors[6];
    const char *color_names[] = {"red", "green", "blue", "yellow", "magenta", "cyan"};

    srand(time(NULL));

    // X11 setup
    display = XOpenDisplay(NULL);

    if (!display) {
        fprintf(stderr, "Unable to open X display\n");
        exit(1);
    }

    screen = DefaultScreen(display);

    char *window_id = getenv("XSCREENSAVER_WINDOW");

    if (window_id && *window_id) {
        // Running under xscreensaver
        win = (Window) strtoul(window_id, NULL, 0);
    } else {
        // Running standalone
        win = XCreateSimpleWindow(display, RootWindow(display, screen),
                                  0, 0, WINDOW_WIDTH, WINDOW_HEIGHT,
                                  0, BlackPixel(display, screen),
                                  BlackPixel(display, screen));

        XMapWindow(display, win);
    }

    gc = XCreateGC(display, win, 0, NULL);
    colormap = DefaultColormap(display, screen);

    // Setup colors
    for (int i = 0; i < 6; i++) {
        if (!XParseColor(display, colormap, color_names[i], &colors[i]) ||
            !XAllocColor(display, colormap, &colors[i])) {
            fprintf(stderr, "Unable to allocate color: %s\n", color_names[i]);
        exit(1);
            }
    }

    // Setup clocks
    Clock clocks[MAX_CLOCKS];
    int clockCount = 0;
    setupClocks(clocks, &clockCount, colors, MAX_CLOCKS);

    // Event handling
    XSelectInput(display, win, StructureNotifyMask | ExposureMask);
    time_t lastRefresh = time(NULL);
    XEvent event; // Reserved for future X11 event handling
    (void)event;

    while (1) {
        // Get current time
        time_t now = time(NULL);

        if (difftime(now, lastRefresh) >= REFRESH_INTERVAL) {
            setupClocks(clocks, &clockCount, colors, MAX_CLOCKS);
            lastRefresh = now;
        }

        XClearWindow(display, win);

        // Draw all clocks
        for (int i = 0; i < clockCount; i++) {
            drawClock(display, win, gc, clocks[i].x, clocks[i].y, clocks[i].radius, now, clocks[i].color, clocks[i].dotColor);
        }

        XFlush(display);
        usleep(FRAME_DURATION);  // Adjusted frame rate
    }

    // Cleanup
    XFreeGC(display, gc);
    XDestroyWindow(display, win);
    XCloseDisplay(display);
    return 0;
}
