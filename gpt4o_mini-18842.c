//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define PIXEL_SIZE 2 // Size of each pixel
#define HEIGHT 11    // Height of the pixel art
#define WIDTH 11     // Width of the pixel art

// Function to print a pixel at a specified coordinate
void print_pixel(int x, int y, char color) {
    // Move the cursor to the desired position
    printf("\033[%d;%dH%c", y * PIXEL_SIZE, x * PIXEL_SIZE, color);
    // Print space for the pixel size
    for (int i = 0; i < PIXEL_SIZE; i++) {
        for (int j = 0; j < PIXEL_SIZE; j++) {
            printf(" ");
        }
    }
}

// Function to clear the terminal screen
void clear_screen() {
    printf("\033[H\033[J");
}

// Function to draw the pixel art
void draw_cat_face() {
    char pixel_color = '#';

    // Draw face outline
    for (int x = 2; x < 9; x++) {
        print_pixel(x, 1, pixel_color); // top
        print_pixel(x, 2, pixel_color); // second row
    }
    print_pixel(2, 3, pixel_color);   // left ear left
    print_pixel(3, 3, pixel_color);   // left ear middle
    print_pixel(4, 3, pixel_color);   // left ear right
    print_pixel(5, 3, pixel_color);   // right ear left
    print_pixel(6, 3, pixel_color);   // right ear middle
    print_pixel(7, 3, pixel_color);   // right ear right
    for (int x = 2; x < 8; x++) {
        print_pixel(x, 4, pixel_color); // third row
    }
    print_pixel(3, 5, pixel_color);   // left eye
    print_pixel(5, 5, pixel_color);   // right eye
    print_pixel(4, 6, pixel_color);   // nose
    print_pixel(3, 7, pixel_color);   // left mouth
    print_pixel(5, 7, pixel_color);   // right mouth
    print_pixel(2, 8, pixel_color);   // left side of face
    print_pixel(7, 8, pixel_color);   // right side of face
    print_pixel(3, 9, pixel_color);   // left bottom face
    print_pixel(5, 9, pixel_color);   // right bottom face
}

// Function to display instructions
void print_instructions() {
    printf("Press Ctrl+C to exit.\n");
    printf("The pixel art representation of a cat face will be displayed.\n");
}

int main() {
    // Clear the screen on startup
    clear_screen();

    // Print instructions
    print_instructions();

    // Draw the pixel art
    draw_cat_face();

    // Keep terminal open so user can see art
    while (1) {
        sleep(1);
    }

    return 0;
}