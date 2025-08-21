//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BG_COLOR '\033[40m'
#define FG_COLOR '\033[37m'

void draw_pixel(int x, int y, char color) {
    printf("%c[%d;%dH%c", 27, y, x, color);
}

int main() {
    srand(time(NULL));

    int romeo_x = rand() % WIDTH;
    int romeo_y = rand() % HEIGHT;
    char romeo_color = FG_COLOR;

    int juliet_x = rand() % WIDTH;
    int juliet_y = rand() % HEIGHT;
    char juliet_color = FG_COLOR;

    int background_color = rand() % 6 + 30;

    printf("%c[%d;%dH", 27, 0, 0);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c[%d;%dH%c", 27, i, j, BG_COLOR);
        }
    }

    draw_pixel(romeo_x, romeo_y, romeo_color);
    draw_pixel(juliet_x, juliet_y, juliet_color);

    printf("%c[%d;%dH", 27, romeo_y, romeo_x);
    printf("Romeo");

    printf("%c[%d;%dH", 27, juliet_y, juliet_x);
    printf("Juliet");

    printf("%c[%d;%dH", 27, rand() % HEIGHT, rand() % WIDTH);
    printf("Star-crossed lovers");

    printf("\033[%d;%dH", background_color, 0);
    printf("Romeo and Juliet");

    return 0;
}