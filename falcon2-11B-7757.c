//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITER 1000

int main() {
    int width = 800;
    int height = 800;
    int max_x = width / 2;
    int max_y = height / 2;

    int pixels[width][height];
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            pixels[x][y] = 0;
        }
    }

    for (int i = 0; i < MAX_ITER; i++) {
        for (int x = 0; x < width; x++) {
            for (int y = 0; y < height; y++) {
                int x_pos = (int)((double)x / width * 2 - 1);
                int y_pos = (int)((double)y / height * 2 - 1);
                int intensity = 0;

                for (int j = 0; j < 3; j++) {
                    intensity += pow(x_pos - j, 2) + pow(y_pos - j, 2);
                }

                if (intensity < 4) {
                    pixels[x][y] = 1;
                }
            }
        }
    }

    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            if (pixels[x][y] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}