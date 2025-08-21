//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define DROPS 10

char weather[HEIGHT][WIDTH];

void init_weather() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i][j] = '.';
        }
    }
}

void draw_weather() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", weather[i][j]);
        }
        printf("\n");
    }
}

void simulate_weather() {
    int num_drops = rand() % (DROPS + 1);

    for (int i = 0; i < num_drops; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (weather[y][x] == '.') {
            weather[y][x] = '*';
        }
    }
}

int main() {
    srand(time(NULL));

    init_weather();

    while (1) {
        system("clear");
        draw_weather();
        simulate_weather();
        usleep(100000);
    }

    return 0;
}