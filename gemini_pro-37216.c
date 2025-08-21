//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
    // Initialize the image with random pixels
    char image[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x] = rand() % 256;
        }
    }

    // Create a window to display the image
    int window_width = WIDTH * 2;
    int window_height = HEIGHT * 2;
    char window[window_height][window_width];
    for (int y = 0; y < window_height; y++) {
        for (int x = 0; x < window_width; x++) {
            window[y][x] = ' ';
        }
    }

    // Draw the image in the window
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            char pixel = image[y][x];
            if (pixel < 128) {
                window[y*2][x*2] = '.';
                window[y*2][x*2+1] = ',';
                window[y*2+1][x*2] = '_';
                window[y*2+1][x*2+1] = ' ';
            } else {
                window[y*2][x*2] = '*';
                window[y*2][x*2+1] = '*';
                window[y*2+1][x*2] = '*';
                window[y*2+1][x*2+1] = '*';
            }
        }
    }

    // Display the window
    for (int y = 0; y < window_height; y++) {
        for (int x = 0; x < window_width; x++) {
            printf("%c", window[y][x]);
        }
        printf("\n");
    }

    return 0;
}