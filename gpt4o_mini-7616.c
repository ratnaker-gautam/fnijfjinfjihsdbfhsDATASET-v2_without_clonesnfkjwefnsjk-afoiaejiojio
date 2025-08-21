//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 15

// Color definitions
#define COLOR_RESET "\033[0m"
#define COLOR_FLOWER "\033[31m"  // Red
#define COLOR_STEM "\033[32m"    // Green
#define COLOR_BACKGROUND "\033[40m" // Black background

// Function to initialize the canvas with a flower and stem
void initialize_canvas(char canvas[HEIGHT][WIDTH]) {
    // Clear the canvas
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }

    // Create petals
    canvas[4][9] = 'o'; canvas[4][10] = 'o';
    canvas[3][8] = 'o'; canvas[3][11] = 'o';
    canvas[2][7] = 'o'; canvas[2][12] = 'o';
    canvas[5][8] = 'o'; canvas[5][11] = 'o';

    // Create stem
    for (int i = 6; i < 10; i++) {
        canvas[i][9] = '|';
    }
}

// Function to print the canvas
void print_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (canvas[y][x] == 'o') {
                printf(COLOR_FLOWER "%c " COLOR_RESET, canvas[y][x]);
            } else if (canvas[y][x] == '|') {
                printf(COLOR_STEM "%c " COLOR_RESET, canvas[y][x]);
            } else {
                printf(COLOR_BACKGROUND "  " COLOR_RESET);
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    char canvas[HEIGHT][WIDTH];

    // Initialize canvas
    initialize_canvas(canvas);
    
    // Print pixel art
    printf(COLOR_BACKGROUND);
    print_canvas(canvas);
    
    // Reset color
    printf(COLOR_RESET);

    return 0;
}