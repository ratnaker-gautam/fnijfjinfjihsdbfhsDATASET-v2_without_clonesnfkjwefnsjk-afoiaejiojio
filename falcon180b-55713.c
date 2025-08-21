//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 20
#define DELAY 100000 // 100ms

enum {
    SUNNY,
    CLOUDY,
    RAINY,
    THUNDERSTORM
};

void init(int weather[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            weather[y][x] = SUNNY;
        }
    }
}

void print_weather(int weather[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            switch (weather[y][x]) {
                case SUNNY:
                    printf(". ");
                    break;
                case CLOUDY:
                    printf(" : ");
                    break;
                case RAINY:
                    printf(" * ");
                    break;
                case THUNDERSTORM:
                    printf(" @ ");
                    break;
            }
        }
        printf("\n");
    }
}

void update_weather(int weather[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            switch (weather[y][x]) {
                case SUNNY:
                    if (rand() % 2 == 0) {
                        weather[y][x] = CLOUDY;
                    }
                    break;
                case CLOUDY:
                    if (rand() % 3 == 0) {
                        weather[y][x] = RAINY;
                    }
                    break;
                case RAINY:
                    if (rand() % 4 == 0) {
                        weather[y][x] = THUNDERSTORM;
                    }
                    break;
                case THUNDERSTORM:
                    if (rand() % 5 == 0) {
                        weather[y][x] = CLOUDY;
                    }
                    break;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int weather[HEIGHT][WIDTH];
    init(weather);

    while (1) {
        print_weather(weather);
        update_weather(weather);
        usleep(DELAY);
    }

    return 0;
}