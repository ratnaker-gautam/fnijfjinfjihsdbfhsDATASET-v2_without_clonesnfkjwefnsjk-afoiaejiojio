//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 16
#define HEIGHT 16
#define COLORS 6

void clear_screen() {
    printf("\033[2J");
}

void gotoxy(int x, int y) {
    printf("\033[%d;%dH", y, x);
}

void random_pixel(int x, int y, int color) {
    gotoxy(x, y);
    printf("\033[%dm\u2588", color + 30);
}

void draw_cyberpunk_pixel(int x, int y) {
    static const int patterns[COLORS][3] = {
        {0, 1, 2},
        {4, 5, 6},
        {1, 2, 3},
        {4, 5, 6},
        {2, 3, 4},
        {5, 6, 4}
    };

    int color = rand() % COLORS;
    int pattern = rand() % 3;

    random_pixel(x, y, patterns[color][pattern]);
    random_pixel(x + 1, y, patterns[color][(pattern + 1) % 3]);
    random_pixel(x + 1, y + 1, patterns[color][pattern]);
}

void generate_cyberpunk_art() {
    clear_screen();
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            draw_cyberpunk_pixel(x, y);
        }
    }

    gotoxy(0, HEIGHT + 2);
    printf("Press any key to exit...");
    getchar();
}

int main() {
    generate_cyberpunk_art();
    return 0;
}