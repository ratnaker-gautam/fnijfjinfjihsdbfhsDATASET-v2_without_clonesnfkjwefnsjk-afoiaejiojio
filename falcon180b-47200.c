//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 80
#define HEIGHT 25
#define NUM_COLORS 16

// Define colors
int colors[NUM_COLORS] = {
    0x000000,  // Black
    0xFF0000,  // Red
    0x00FF00,  // Green
    0xFFFF00,  // Yellow
    0x0000FF,  // Blue
    0xFF00FF,  // Magenta
    0x00FFFF,  // Cyan
    0xFFFFFF,  // White
    0x800000,  // Dark Red
    0x008000,  // Dark Green
    0xFF8000,  // Dark Yellow
    0x000080,  // Dark Blue
    0xFF0080,  // Dark Magenta
    0x008080,  // Dark Cyan
    0xC0C0C0,  // Gray
    0xFFC0C0,  // Light Red
    0xC0FFC0,  // Light Green
};

// Generate random color
int rand_color() {
    return colors[rand() % NUM_COLORS];
}

// Set pixel color
void set_pixel(int x, int y, int color) {
    printf("\033[38;5;%dm ", color);
}

// Clear screen
void clear_screen() {
    system("clear");
}

// Generate random art
void generate_art() {
    srand(time(NULL));
    clear_screen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            set_pixel(j, i, rand_color());
        }
    }
}

// Main function
int main() {
    generate_art();
    return 0;
}