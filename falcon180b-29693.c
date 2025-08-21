//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_ITERATIONS 1000

int main() {
    srand(time(NULL));

    int screen[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = rand() % 256;
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int count = 0;
            int color = screen[i][j];

            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    int x = i + k;
                    int y = j + l;

                    if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH) {
                        if (abs(screen[x][y] - color) <= 32) {
                            count++;
                        }
                    }
                }
            }

            if (count < 5) {
                screen[i][j] = 0;
            }
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (screen[i][j]!= 0) {
                int r = (screen[i][j] >> 16) & 0xFF;
                int g = (screen[i][j] >> 8) & 0xFF;
                int b = screen[i][j] & 0xFF;

                printf("%d,%d,%d\n", r, g, b);
            }
        }
    }

    return 0;
}