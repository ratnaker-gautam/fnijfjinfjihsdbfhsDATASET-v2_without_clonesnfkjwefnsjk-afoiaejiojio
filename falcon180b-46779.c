//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLOR 100

int main() {
    srand(time(NULL));
    int pixels[WIDTH][HEIGHT];
    int colors[MAX_COLOR];
    int color_count = 0;

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            pixels[i][j] = rand() % MAX_COLOR;
        }
    }

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int color = pixels[i][j];

            if (color_count == MAX_COLOR) {
                break;
            }

            if (color!= 0) {
                colors[color_count++] = color;
            }
        }
    }

    printf("P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int color = pixels[j][i];

            if (color == 0) {
                color = colors[rand() % color_count];
            }

            printf("%d ", color);
        }
        printf("\n");
    }

    return 0;
}