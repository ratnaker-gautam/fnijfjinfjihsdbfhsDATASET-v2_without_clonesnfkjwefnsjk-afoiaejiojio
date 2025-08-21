//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 16
#define HEIGHT 16

// Define pixel characters
#define PIXEL_ON '#'
#define PIXEL_OFF ' '

// Function to initialize the canvas
void init_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = PIXEL_OFF;
        }
    }
}

// Function to print the canvas
void print_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

// Function to draw a pixel on the canvas
void draw_pixel(char canvas[HEIGHT][WIDTH], int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = PIXEL_ON;
    }
}

// Function to draw a simple house
void draw_house(char canvas[HEIGHT][WIDTH]) {
    // Draw the roof
    draw_pixel(canvas, 7, 0);
    draw_pixel(canvas, 6, 1);
    draw_pixel(canvas, 5, 2);
    draw_pixel(canvas, 8, 1);
    draw_pixel(canvas, 9, 2);
    
    // Draw the walls
    for (int i = 3; i < 10; i++) {
        draw_pixel(canvas, 5, i);
        draw_pixel(canvas, 9, i);
    }

    // Draw the door
    draw_pixel(canvas, 7, 7);
    draw_pixel(canvas, 7, 8);
    draw_pixel(canvas, 8, 8);
}

// Function to draw a simple tree
void draw_tree(char canvas[HEIGHT][WIDTH]) {
    // Draw the tree trunk
    draw_pixel(canvas, 2, 9);
    draw_pixel(canvas, 2, 10);
    draw_pixel(canvas, 2, 11);
    
    // Draw the leaves (triangular shape)
    draw_pixel(canvas, 1, 8);
    draw_pixel(canvas, 2, 8);
    draw_pixel(canvas, 3, 8);
    draw_pixel(canvas, 0, 7);
    draw_pixel(canvas, 1, 7);
    draw_pixel(canvas, 2, 7);
    draw_pixel(canvas, 3, 7);
    draw_pixel(canvas, 4, 7);
}

// Function to clear the canvas
void clear_canvas(char canvas[HEIGHT][WIDTH]) {
    init_canvas(canvas);
}

// Main function
int main() {
    char canvas[HEIGHT][WIDTH];
    
    // Initialize canvas
    init_canvas(canvas);
    
    // Draw the house and tree
    draw_house(canvas);
    draw_tree(canvas);
    
    // Print out the canvas to the console
    printf("\nPixel Art Canvas:\n");
    print_canvas(canvas);
    
    return 0;
}