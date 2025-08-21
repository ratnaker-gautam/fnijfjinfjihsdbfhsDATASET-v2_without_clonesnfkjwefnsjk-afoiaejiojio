//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 10

char art[HEIGHT][WIDTH];

void draw_line(int x, int y, char c) {
    int i;
    for (i = 0; i < WIDTH; i++) {
        art[y][i] = (i == x) ? c : ' ';
    }
}

void generate_apocalypse() {
    int i, j, k;

    memset(art, ' ', WIDTH * HEIGHT);

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH / 2; j++) {
            if (i % 2 == 0) {
                draw_line(j, i, '*');
            } else {
                for (k = 0; k < WIDTH; k++) {
                    if ((k == j || k == WIDTH - j) && i < HEIGHT / 2) {
                        draw_line(k, i, '#');
                    }
                }
            }
        }
    }
}

void print_art() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            putchar(art[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    generate_apocalypse();
    print_art();
    return 0;
}