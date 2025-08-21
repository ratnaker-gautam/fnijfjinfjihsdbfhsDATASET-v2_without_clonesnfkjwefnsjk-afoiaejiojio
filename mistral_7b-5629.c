//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 10

void draw_square(int x, int y, char fill) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (i == 0 || i == 4 || j == 0 || j == 4) {
                printf("%c", fill);
            } else {
                printf(" ");
            }
        }
        if (i != 2) {
            printf("\n");
        }
    }
}

void draw_rectangle(int x, int y, int width, int height, char fill) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (i < height - 1 || j < width - 1) {
                printf(" ");
            } else {
                printf("%c", fill);
            }
        }
        printf("\n");
    }
}

void draw_triangle(int x, int y, char fill) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j <= i; j++) {
            printf("%c", fill);
        }
        printf("\n");
    }
}

int main() {
    int shape = 1;
    char fill = '*';

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (shape == 1) {
                draw_square(j, i, fill);
            } else if (shape == 2) {
                draw_rectangle(j, i, WIDTH, HEIGHT, fill);
            } else if (shape == 3) {
                draw_triangle(j, i, fill);
            }
        }

        if (shape != 1) {
            shape = 1;
            printf("\n");
        }
    }

    return 0;
}