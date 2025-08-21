//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define CHAR_SIZE 8
#define COLORS 7

enum pixel_color {
    BLACK,
    WHITE,
    RED,
    GREEN,
    BLUE,
    YELLOW,
    CYAN,
    MAGENTA
};

void init_screen() {
    system("clear");
    printf("\033[?25l"); // hide cursor
}

void set_pixel(int x, int y, enum pixel_color color) {
    printf("\033[%d;%d;%dm ", color, x, y);
}

void clear_screen() {
    system("clear");
    printf("\033[?25h"); // show cursor
}

int main() {
    srand(time(NULL));

    init_screen();

    int x, y;
    enum pixel_color color;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            color = rand() % COLORS;
            set_pixel(x * CHAR_SIZE, y * CHAR_SIZE, color);
        }
    }

    getchar();

    clear_screen();

    return 0;
}