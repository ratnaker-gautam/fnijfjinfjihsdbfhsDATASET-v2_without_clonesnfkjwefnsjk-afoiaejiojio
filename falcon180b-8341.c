//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define RAINDROPS 100

char weather[HEIGHT][WIDTH];

void initweather() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i][j] = '.';
        }
    }
}

void drawweather() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", weather[i][j]);
        }
        printf("\n");
    }
}

void raindrop(int x, int y) {
    weather[y][x] = '*';
}

void movewater() {
    for (int i = 1; i < HEIGHT - 1; i++) {
        for (int j = 1; j < WIDTH - 1; j++) {
            if (weather[i][j] == '*') {
                if (weather[i - 1][j] == '.') {
                    weather[i][j] = '.';
                    weather[i - 1][j] = '*';
                } else if (weather[i + 1][j] == '.') {
                    weather[i][j] = '.';
                    weather[i + 1][j] = '*';
                } else if (weather[i][j - 1] == '.') {
                    weather[i][j] = '.';
                    weather[i][j - 1] = '*';
                } else if (weather[i][j + 1] == '.') {
                    weather[i][j] = '.';
                    weather[i][j + 1] = '*';
                }
            }
        }
    }
}

void rainstorm() {
    srand(time(0));
    for (int i = 0; i < RAINDROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (weather[y][x] == '.') {
            raindrop(x, y);
        }
    }
}

int main() {
    initweather();
    while (1) {
        system("clear");
        drawweather();
        usleep(100000);
        movewater();
        usleep(100000);
        rainstorm();
        usleep(100000);
    }
    return 0;
}