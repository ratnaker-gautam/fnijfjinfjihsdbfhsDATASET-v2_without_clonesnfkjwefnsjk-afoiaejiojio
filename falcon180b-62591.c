//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define DROPS 500

enum {
    CLEAR = 0,
    CLOUDY = 1,
    RAINY = 2
};

void init_weather(int weather[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            weather[i][j] = CLEAR;
        }
    }
}

void print_weather(int weather[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            switch (weather[i][j]) {
                case CLEAR:
                    printf(" ");
                    break;
                case CLOUDY:
                    printf(". ");
                    break;
                case RAINY:
                    printf("*");
                    break;
            }
        }
        printf("\n");
    }
}

void simulate_weather(int weather[HEIGHT][WIDTH], int drops) {
    srand(time(NULL));

    for (int i = 0; i < drops; ++i) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (weather[y][x] == CLEAR) {
            weather[y][x] = RAINY;
        }
    }
}

int main() {
    int weather[HEIGHT][WIDTH];
    init_weather(weather);

    int drops = DROPS;
    simulate_weather(weather, drops);

    printf("The weather forecast for today:\n");
    print_weather(weather);

    return 0;
}