//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

// Function prototypes
void initialize_canvas(char canvas[HEIGHT][WIDTH]);
void draw_pixel(char canvas[HEIGHT][WIDTH], int x, int y, char symbol);
void display_canvas(char canvas[HEIGHT][WIDTH]);
void generate_art(char canvas[HEIGHT][WIDTH]);

int main() {
    char canvas[HEIGHT][WIDTH];
    initialize_canvas(canvas);
    generate_art(canvas);
    display_canvas(canvas);
    return 0;
}

// Initializes the canvas with spaces
void initialize_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

// Draws a pixel on the canvas at a specific coordinate with a given symbol
void draw_pixel(char canvas[HEIGHT][WIDTH], int x, int y, char symbol) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = symbol;
    }
}

// Displays the canvas to the console
void display_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

// Generates random pixel art on the canvas
void generate_art(char canvas[HEIGHT][WIDTH]) {
    srand(time(NULL)); // Seed for randomness

    // Randomly draw symbols on the canvas
    for (int i = 0; i < 100; i++) { // Draw 100 pixels randomly
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        char symbol = (i % 2 == 0) ? '*' : '#'; // Alternate between symbols
        draw_pixel(canvas, x, y, symbol);
    }

    // Create a smiley face in the center
    draw_pixel(canvas, 9, 4, 'O'); // Left eye
    draw_pixel(canvas, 10, 4, 'O'); // Right eye
    draw_pixel(canvas, 8, 5, '_'); // Left smile
    draw_pixel(canvas, 9, 5, '_'); // Middle smile
    draw_pixel(canvas, 10, 5, '_'); // Right smile
    draw_pixel(canvas, 11, 5, '_'); // Right edge of smile
    draw_pixel(canvas, 9, 6, '-'); // Left edge of smile
    draw_pixel(canvas, 10, 6, '-'); // Right edge of smile

    // Add border around the canvas
    for (int x = 0; x < WIDTH; x++) {
        draw_pixel(canvas, x, 0, '#'); // Top border
        draw_pixel(canvas, x, HEIGHT - 1, '#'); // Bottom border
    }
    for (int y = 0; y < HEIGHT; y++) {
        draw_pixel(canvas, 0, y, '#'); // Left border
        draw_pixel(canvas, WIDTH - 1, y, '#'); // Right border
    }
}