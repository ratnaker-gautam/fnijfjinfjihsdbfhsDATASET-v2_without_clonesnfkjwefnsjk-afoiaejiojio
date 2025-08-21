//Code Llama-13B DATASET v1.0 Category: Pixel Art Generator ; Style: thoughtful
/*
 * Pixel Art Generator
 *
 * Generates a randomized pixel art image
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define NUM_COLORS 8

// function to generate a random color
int randColor() {
    int color = rand() % NUM_COLORS;
    switch (color) {
        case 0: return 0xFF0000; // red
        case 1: return 0x00FF00; // green
        case 2: return 0x0000FF; // blue
        case 3: return 0xFFFF00; // yellow
        case 4: return 0xFF00FF; // magenta
        case 5: return 0x00FFFF; // cyan
        case 6: return 0xFFFFFF; // white
        case 7: return 0x000000; // black
        default: return 0x000000; // error
    }
}

// function to generate a random position
int randPos(int width, int height) {
    return rand() % (width * height);
}

// function to generate a random size
int randSize() {
    return rand() % 5 + 1;
}

int main() {
    srand(time(NULL));

    // initialize the pixel buffer
    int buffer[WIDTH * HEIGHT];
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        buffer[i] = 0;
    }

    // generate the pixel art
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int color = randColor();
        int size = randSize();
        int x = randPos(WIDTH, HEIGHT);
        int y = randPos(WIDTH, HEIGHT);

        for (int j = 0; j < size; j++) {
            for (int k = 0; k < size; k++) {
                int index = (y + j) * WIDTH + (x + k);
                if (index >= 0 && index < WIDTH * HEIGHT) {
                    buffer[index] = color;
                }
            }
        }
    }

    // print the pixel art
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        printf("\033[48;5;%dm  \033[0m", buffer[i]);
        if ((i + 1) % WIDTH == 0) {
            printf("\n");
        }
    }

    return 0;
}