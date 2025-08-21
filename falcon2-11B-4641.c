//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x;
    int y;
    char color;
} Pixel;

int main(int argc, char *argv[]) {
    Pixel pixels[WIDTH][HEIGHT];
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            pixels[i][j].x = i;
            pixels[i][j].y = j;
            pixels[i][j].color = '*';
        }
    }

    printf("Pixel Art Generator\n");
    printf("-------------------\n");

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (j == 5) {
                pixels[i][j].color = 'O';
            }
            if (j == 8) {
                pixels[i][j].color = 'X';
            }
            if (j == 3) {
                pixels[i][j].color = 'H';
            }
            if (j == 7) {
                pixels[i][j].color = 'P';
            }
            if (i == 5) {
                pixels[i][j].color = 'Q';
            }
            if (i == 8) {
                pixels[i][j].color = 'S';
            }
            if (i == 3) {
                pixels[i][j].color = 'W';
            }
            if (i == 7) {
                pixels[i][j].color = 'R';
            }

            printf("%c ", pixels[i][j].color);
        }
        printf("\n");
    }

    return 0;
}