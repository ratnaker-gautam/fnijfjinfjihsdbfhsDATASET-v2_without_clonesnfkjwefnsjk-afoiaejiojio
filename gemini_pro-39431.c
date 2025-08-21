//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

// Define the canvas size
#define WIDTH  80
#define HEIGHT 25

// Define the ASCII characters used for the art
#define CHARS  " .:-=+*#%@"

// Define the number of characters to use for each color
#define COLORS 8

// Define the palette of colors
static const char* palette[COLORS] = {
    "#000000", // Black
    "#FF0000", // Red
    "#00FF00", // Green
    "#FFFF00", // Yellow
    "#0000FF", // Blue
    "#FF00FF", // Magenta
    "#00FFFF", // Cyan
    "#FFFFFF", // White
};

// Define the canvas
static char canvas[HEIGHT][WIDTH + 1];

// Define the current color
static int color = 0;

// Define the current character
static int character = 0;

// Define the current position
static int x = 0;
static int y = 0;

// Draw a line from (x1, y1) to (x2, y2)
void draw_line(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x2 < x1) ? -1 : 1;
    int sy = (y2 < y1) ? -1 : 1;
    int err = dx - dy;

    while (x1 != x2 || y1 != y2) {
        canvas[y1][x1] = CHARS[character];

        if (err > 0) {
            x1 += sx;
            err -= dy;
        } else if (err < 0) {
            y1 += sy;
            err += dx;
        }
    }
}

// Fill a region with a color
void fill_region(int x, int y, int color) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || canvas[y][x] != ' ') {
        return;
    }

    canvas[y][x] = CHARS[character];

    fill_region(x + 1, y, color);
    fill_region(x - 1, y, color);
    fill_region(x, y + 1, color);
    fill_region(x, y - 1, color);
}

// Set the current color
void set_color(int color) {
    if (color < 0 || color >= COLORS) {
        return;
    }

    character = color;
}

// Set the current character
void set_character(int character) {
    if (character < 0 || character >= strlen(CHARS)) {
        return;
    }

    character = character;
}

// Move the cursor to a new position
void move_to(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }

    x = x;
    y = y;
}

// Draw a point at the current position
void draw_point() {
    canvas[y][x] = CHARS[character];
}

// Clear the canvas
void clear_canvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

// Print the canvas to the console
void print_canvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", canvas[y][x]);
        }

        printf("\n");
    }
}

// Main function
int main() {
    // Clear the canvas
    clear_canvas();

    // Draw a line
    draw_line(0, 0, WIDTH - 1, 0);

    // Fill a region
    fill_region(WIDTH / 2, HEIGHT / 2, 1);

    // Set the current color
    set_color(2);

    // Set the current character
    set_character(5);

    // Move the cursor to a new position
    move_to(WIDTH / 2, HEIGHT / 2);

    // Draw a point
    draw_point();

    // Print the canvas to the console
    print_canvas();

    return 0;
}