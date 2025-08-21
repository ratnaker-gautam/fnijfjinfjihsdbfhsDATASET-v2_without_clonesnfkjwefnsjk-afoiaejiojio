//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

int image[HEIGHT][WIDTH];

void init() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }
}

void display() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

void apply_filter(int filter[3][3], int x, int y) {
    int r = 0, g = 0, b = 0;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            int cx = x + i - 1;
            int cy = y + j - 1;

            if (cx >= 0 && cy >= 0 && cx < WIDTH && cy < HEIGHT) {
                r += image[cy][cx] * filter[i][j];
                g += image[cy][cx] * filter[i][j];
                b += image[cy][cx] * filter[i][j];
            }
        }
    }

    image[y][x] = (r + g + b) / 9;
}

int main() {
    srand(time(NULL));
    init();
    display();

    int filter[3][3] = {{1, 1, 1}, {1, 1, 1}, {1, 1, 1}};

    apply_filter(filter, 0, 0);

    display();

    return 0;
}