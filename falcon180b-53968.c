//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50
#define PIXEL_SIZE 2

#define BLACK 0
#define WHITE 1

int main() {
    srand(time(NULL));

    // Initialize the screen with random pixels
    int screen[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = rand() % 2;
        }
    }

    // Print the initial screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (screen[y][x] == BLACK) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }

    // Main loop
    while (1) {
        // Clear the screen
        system("clear");

        // Generate a new screen with random pixels
        int new_screen[HEIGHT][WIDTH];
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                new_screen[y][x] = rand() % 2;
            }
        }

        // Print the new screen
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (new_screen[y][x] == BLACK) {
                    printf("  ");
                } else {
                    printf("██");
                }
            }
            printf("\n");
        }

        // Wait for a key press
        char c = getchar();

        // Exit on ESC key
        if (c == 27) {
            break;
        }
    }

    return 0;
}