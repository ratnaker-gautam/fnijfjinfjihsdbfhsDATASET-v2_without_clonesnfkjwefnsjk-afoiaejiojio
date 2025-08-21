//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20

// Function declarations
void clear_screen();
void draw_pixel(int x, int y, char pixel, char canvas[HEIGHT][WIDTH]);
void display_canvas(char canvas[HEIGHT][WIDTH]);
void create_pixel_art(char canvas[HEIGHT][WIDTH]);
void draw_house(char canvas[HEIGHT][WIDTH]);
void draw_tree(char canvas[HEIGHT][WIDTH]);
void draw_sun(char canvas[HEIGHT][WIDTH]);

int main() {
    char canvas[HEIGHT][WIDTH];
    // Initialize the canvas with empty spaces
    memset(canvas, ' ', sizeof(canvas));

    create_pixel_art(canvas);
    
    // Display the generated pixel art
    clear_screen();
    display_canvas(canvas);

    return 0;
}

// Function to clear the screen
void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the terminal screen
}

// Function to draw a single pixel on the canvas
void draw_pixel(int x, int y, char pixel, char canvas[HEIGHT][WIDTH]) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = pixel;
    }
}

// Function to display the canvas
void display_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

// Function to create pixel art
void create_pixel_art(char canvas[HEIGHT][WIDTH]) {
    draw_house(canvas);
    draw_tree(canvas);
    draw_sun(canvas);
}

// Function to draw a house
void draw_house(char canvas[HEIGHT][WIDTH]) {
    // Draw the roof
    draw_pixel(15, 1, '^', canvas);
    draw_pixel(14, 2, '/', canvas);
    draw_pixel(15, 2, '_', canvas);
    draw_pixel(16, 2, '\\', canvas);
    
    // Draw the house body
    for (int y = 3; y < 8; y++) {
        draw_pixel(13, y, '|', canvas);
        draw_pixel(17, y, '|', canvas);
    }
    for (int x = 13; x <= 17; x++) {
        draw_pixel(x, 8, '_', canvas);
    }
    draw_pixel(15, 5, 'O', canvas); // a window
    draw_pixel(15, 7, '!', canvas); // a door
}

// Function to draw a tree
void draw_tree(char canvas[HEIGHT][WIDTH]) {
    // Draw the trunk
    for (int y = 10; y < 13; y++) {
        draw_pixel(5, y, '#', canvas);
    }
    // Draw the leaves
    draw_pixel(4, 9, '*', canvas);
    draw_pixel(5, 8, '*', canvas);
    draw_pixel(6, 9, '*', canvas);
    draw_pixel(3, 8, '*', canvas);
    draw_pixel(7, 8, '*', canvas);
}

// Function to draw the sun
void draw_sun(char canvas[HEIGHT][WIDTH]) {
    // Draw the sun at the top-right corner
    for (int x = 32; x <= 36; x++) {
        draw_pixel(x, 2, 'O', canvas);
        draw_pixel(x, 3, 'O', canvas);
    }
    draw_pixel(34, 1, 'O', canvas); // center of the sun
}