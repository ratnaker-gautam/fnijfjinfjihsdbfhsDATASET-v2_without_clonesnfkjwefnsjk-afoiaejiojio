//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define PIXEL_SIZE 10
#define NUM_COLORS 8

enum color {
    BLACK,
    WHITE,
    RED,
    GREEN,
    BLUE,
    YELLOW,
    ORANGE,
    PURPLE
};

void init_screen(enum color bg_color) {
    int i, j;
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            set_pixel(j, i, bg_color);
        }
    }
}

void set_pixel(int x, int y, enum color color) {
    printf("\033[%d;%dH ", y, x);
    switch(color) {
        case BLACK:
            printf("\033[30m");
            break;
        case WHITE:
            printf("\033[37m");
            break;
        case RED:
            printf("\033[31m");
            break;
        case GREEN:
            printf("\033[32m");
            break;
        case BLUE:
            printf("\033[34m");
            break;
        case YELLOW:
            printf("\033[33m");
            break;
        case ORANGE:
            printf("\033[33m");
            break;
        case PURPLE:
            printf("\033[35m");
            break;
    }
    printf("\033[0m");
}

int main() {
    srand(time(NULL));
    int i, j;
    enum color bg_color = BLACK;
    enum color fg_color = WHITE;
    init_screen(bg_color);
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            if(i % 2 == 0 && j % 2 == 0) {
                set_pixel(j * PIXEL_SIZE, i * PIXEL_SIZE, bg_color);
            } else {
                set_pixel(j * PIXEL_SIZE, i * PIXEL_SIZE, fg_color);
            }
        }
        printf("\n");
    }
    return 0;
}