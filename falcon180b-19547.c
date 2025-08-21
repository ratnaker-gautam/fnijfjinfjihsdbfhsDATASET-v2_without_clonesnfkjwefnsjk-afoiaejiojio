//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Weather conditions
#define CLEAR_SKY '.'
#define LIGHT_CLOUD '~'
#define HEAVY_CLOUD '*'
#define RAIN 'R'
#define THUNDERSTORM 'T'

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create weather map
    char weather_map[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather_map[i][j] = CLEAR_SKY;
        }
    }

    // Simulate weather changes
    int changes = 0;
    while (changes < 10) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        switch (weather_map[y][x]) {
            case CLEAR_SKY:
                if (rand() % 2 == 0) {
                    weather_map[y][x] = LIGHT_CLOUD;
                } else {
                    weather_map[y][x] = HEAVY_CLOUD;
                }
                break;
            case LIGHT_CLOUD:
                if (rand() % 3 == 0) {
                    weather_map[y][x] = RAIN;
                } else {
                    weather_map[y][x] = CLEAR_SKY;
                }
                break;
            case HEAVY_CLOUD:
                if (rand() % 2 == 0) {
                    weather_map[y][x] = RAIN;
                } else {
                    weather_map[y][x] = THUNDERSTORM;
                }
                break;
            case RAIN:
                if (rand() % 4 == 0) {
                    weather_map[y][x] = CLEAR_SKY;
                } else {
                    weather_map[y][x] = HEAVY_CLOUD;
                }
                break;
            case THUNDERSTORM:
                if (rand() % 5 == 0) {
                    weather_map[y][x] = RAIN;
                } else {
                    weather_map[y][x] = HEAVY_CLOUD;
                }
                break;
        }

        changes++;
    }

    // Print weather map
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", weather_map[i][j]);
        }
        printf("\n");
    }

    return 0;
}