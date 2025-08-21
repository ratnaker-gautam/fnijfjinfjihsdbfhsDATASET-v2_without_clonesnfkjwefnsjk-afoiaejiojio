//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_COLOR 256

typedef struct {
    int x, y;
    unsigned char color;
} pixel;

pixel screen[HEIGHT][WIDTH];

void init_screen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j].x = i;
            screen[i][j].y = j;
            screen[i][j].color = rand() % MAX_COLOR;
        }
    }
}

void draw_pixel(pixel p) {
    printf("\033[H\033[2J"); // clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (screen[i][j].x == p.x && screen[i][j].y == p.y) {
                printf("\033[38;5;%dm ", p.color);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void draw_screen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            draw_pixel(screen[i][j]);
        }
    }
}

int main() {
    srand(time(NULL));
    init_screen();
    draw_screen();
    return 0;
}