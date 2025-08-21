//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>
#define WIDTH 200
#define HEIGHT 100
#define SCALE 20
int main() {
    // Initialize random seed for pseudo-random number generation
    srand(time(NULL));
    
    // Create an array to store the pixels
    int pixels[WIDTH][HEIGHT];
    
    // Fill the pixels array with white (255)
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            pixels[i][j] = 255;
        }
    }
    
    // Draw the pixels on the screen
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int x = (i * SCALE) - (WIDTH / 2);
            int y = (j * SCALE) - (HEIGHT / 2);
            int r = 255;
            int g = 0;
            int b = 0;
            if (x < 50 && y < 50) {
                r = 0;
                g = 255;
                b = 0;
            } else if (x < 50 && y > 50 && y < 100) {
                r = 255;
                g = 0;
                b = 0;
            } else if (x > 150 && y < 50) {
                r = 0;
                g = 0;
                b = 255;
            } else if (x > 150 && y > 50 && y < 100) {
                r = 255;
                g = 255;
                b = 0;
            } else {
                r = 0;
                g = 0;
                b = 0;
            }
            pixels[i][j] = (r << 16) | (g << 8) | b;
        }
    }
    
    // Display the image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d", pixels[i][j]);
        }
        printf("\n");
    }
    
    return 0;
}