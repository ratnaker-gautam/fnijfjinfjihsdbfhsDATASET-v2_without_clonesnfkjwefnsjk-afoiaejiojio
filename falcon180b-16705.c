//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 50

char weather[HEIGHT][WIDTH];

void init_weather() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i][j] = '.';
        }
    }
}

void draw_weather(int x, int y) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == y && j == x) {
                printf("@");
            } else {
                printf("%c", weather[i][j]);
            }
        }
        printf("\n");
    }
}

void move(int *x, int *y, int dx, int dy) {
    *x += dx;
    *y += dy;
    if (*x < 0) {
        *x = WIDTH - 1;
    } else if (*x >= WIDTH) {
        *x = 0;
    }
    if (*y < 0) {
        *y = HEIGHT - 1;
    } else if (*y >= HEIGHT) {
        *y = 0;
    }
}

int main() {
    srand(time(NULL));
    init_weather();

    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    weather[y][x] = '@';

    while (1) {
        system("clear");
        draw_weather(x, y);
        printf("Press any key to move.\n");
        getchar();

        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        move(&x, &y, dx, dy);

        weather[y][x] = '@';
    }

    return 0;
}