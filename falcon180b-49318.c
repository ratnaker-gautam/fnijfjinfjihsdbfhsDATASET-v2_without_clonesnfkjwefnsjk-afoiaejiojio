//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random color
int rand_color() {
    return rand() % 8 + 1; // 1-8 are valid colors for terminal
}

// Function to clear the screen
void clear() {
    system("clear");
}

// Function to print a pixel
void pixel(int x, int y, int color) {
    printf("\x1b[38;5;%dm ", color);
}

int main() {
    srand(time(NULL)); // Initialize random seed
    int width = 80; // Screen width
    int height = 25; // Screen height
    int bg_color = rand_color(); // Background color
    int fg_color = rand_color(); // Foreground color
    int x, y;

    // Clear the screen and set background color
    clear();
    printf("\x1b[48;5;%dm", bg_color);

    // Generate random pixels
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            if (rand() % 2 == 0) { // 50% chance of foreground color
                pixel(x, y, fg_color);
            } else {
                pixel(x, y, bg_color);
            }
        }
    }

    // Print ASCII art
    printf("\n");
    printf("  _____ _   _ _______\n");
    printf(" |_   _| | | |_   _|\n");
    printf("   | | | | | | | |\n");
    printf("   | | | | | | | |\n");
    printf("   | | | | | | | |\n");
    printf("   |_| |_| |_| |_|\n");

    return 0;
}