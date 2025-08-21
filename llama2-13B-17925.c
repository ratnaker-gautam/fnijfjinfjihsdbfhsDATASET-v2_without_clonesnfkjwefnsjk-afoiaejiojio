//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 640
#define HEIGHT 480

// Global variables
int main(void) {
    // Initialize image data
    unsigned char image[WIDTH * HEIGHT];
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image[i] = (i % 2) ? 255 : 0;
    }

    // Initialize drawing tools
    int tool = 0;
    int penSize = 10;
    int penColor = 255;

    // Initialize canvas
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y * WIDTH + x] = 255;
        }
    }

    // Main loop
    while (1) {
        // Update tool
        switch (tool) {
            case 0:
                // Pen tool
                penSize = getch() * 255 / 10;
                penColor = getch() * 255 / 10;
                break;
            case 1:
                // Eraser tool
                penSize = -getch() * 255 / 10;
                penColor = 255;
                break;
            case 2:
                // Brush tool
                penSize = getch() * 255 / 10;
                penColor = getch() * 255 / 10;
                break;
        }

        // Draw on canvas
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (image[y * WIDTH + x] == penColor) {
                    // Draw pixel
                    if (tool == 0) {
                        image[y * WIDTH + x] = penSize;
                    } else if (tool == 1) {
                        image[y * WIDTH + x] = 0;
                    } else {
                        image[y * WIDTH + x] = penSize + (rand() % 2) * penSize;
                    }
                }
            }
        }

        // Update screen
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                printf("%d", image[y * WIDTH + x]);
            }
            printf("\n");
        }

        // Check for escape key
        if (getch() == 27) {
            break;
        }
    }

    // Clean up
    free(image);
    return 0;
}