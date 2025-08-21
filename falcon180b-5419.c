//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLOR 256

int main(void) {
    srand(time(NULL));
    int image[WIDTH][HEIGHT];
    int colors[MAX_COLOR];
    int color_count = 0;
    int max_iterations = 100;
    int current_iteration = 0;
    int x, y;

    for (int i = 0; i < MAX_COLOR; i++) {
        colors[i] = rand() % 256;
    }

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            image[x][y] = colors[rand() % MAX_COLOR];
        }
    }

    while (current_iteration < max_iterations) {
        for (y = 0; y < HEIGHT; y++) {
            for (x = 0; x < WIDTH; x++) {
                int r = 0;
                int g = 0;
                int b = 0;
                int count = 0;

                for (int dy = -1; dy <= 1; dy++) {
                    for (int dx = -1; dx <= 1; dx++) {
                        int nx = x + dx;
                        int ny = y + dy;

                        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                            r += image[nx][ny] & 0xff0000;
                            g += image[nx][ny] & 0x00ff00;
                            b += image[nx][ny] & 0x0000ff;
                            count++;
                        }
                    }
                }

                if (count > 0) {
                    r /= count;
                    g /= count;
                    b /= count;

                    int index = (r >> 8) + (g >> 8) * WIDTH + (b >> 8) * WIDTH * HEIGHT;

                    if (index >= 0 && index < MAX_COLOR) {
                        image[x][y] = colors[index];
                    }
                }
            }
        }

        current_iteration++;
    }

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%d ", image[x][y]);
        }
        printf("\n");
    }

    return 0;
}