//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define COLORS 8

enum {
    BLACK = 0,
    RED,
    GREEN,
    YELLOW,
    BLUE,
    MAGENTA,
    CYAN,
    WHITE
};

void draw_pixel(int x, int y, int color) {
    printf("\x1b[38;5;%dm ", color + 1);
}

void clear_screen() {
    system("clear");
}

void draw_text(char *text, int x, int y, int color) {
    int i = 0;
    while (text[i]) {
        draw_pixel(x + i * 8, y, color);
        i++;
    }
}

int main() {
    srand(time(NULL));

    int text_color = rand() % COLORS;
    int bg_color = rand() % COLORS;

    clear_screen();

    int x = (WIDTH - strlen("SURPRISED ASCII ART GENERATOR")) / 2;
    int y = HEIGHT / 2 - 3;

    draw_text("SURPRISED ASCII ART GENERATOR", x, y, text_color);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int color = rand() % COLORS;
            draw_pixel(j, i, color);
        }
    }

    printf("\x1b[0m");

    return 0;
}