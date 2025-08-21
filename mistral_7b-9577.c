//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 25
#define WIDTH 50
#define MAX_STARS 200

void clear_screen() {
    printf("\033[2J");
}

void print_star(int x, int y) {
    int random_int;
    if (x > 0 && x < WIDTH && y > 0 && y < HEIGHT) {
        random_int = rand() % 10 + 1;
        if (random_int <= 5) {
            printf("\033[%d;%dH*\033[m", y, x);
        }
    }
}

void draw_sky(int stars[]) {
    int i;
    for (i = 0; i < MAX_STARS; i++) {
        int star_x = rand() % WIDTH;
        int star_y = rand() % HEIGHT;
        while (stars[i] == 1) {
            star_x = rand() % WIDTH;
            star_y = rand() % HEIGHT;
        }
        stars[i] = 1;
        print_star(star_x, star_y);
    }
}

int main() {
    srand(time(NULL));
    int stars[MAX_STARS];
    int i;
    clear_screen();

    for (i = 0; i < HEIGHT; i++) {
        int j;
        for (j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1) {
                printf("\033[%d;%dH#\033[m", i, j);
            } else {
                printf("\033[%d;%dH.\033[m", i, j);
            }
        }
        printf("\n");
    }

    draw_sky(stars);

    while (getchar() != '\n');

    return 0;
}