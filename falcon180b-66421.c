//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 30
#define RAIN_CHANCE 30
#define SUN_CHANCE 50
#define CLOUD_CHANCE 70

enum weather { SUN, CLOUD, RAIN };

void print_weather(enum weather weather) {
    switch (weather) {
        case SUN:
            printf("☀️");
            break;
        case CLOUD:
            printf("☁️");
            break;
        case RAIN:
            printf("🌧️");
            break;
    }
}

int main() {
    srand(time(NULL));

    int height = HEIGHT;
    int width = WIDTH;

    char weather[height][width];

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int chance = rand() % 100;

            if (chance < RAIN_CHANCE) {
                weather[y][x] = RAIN;
            } else if (chance < RAIN_CHANCE + CLOUD_CHANCE) {
                weather[y][x] = CLOUD;
            } else {
                weather[y][x] = SUN;
            }
        }
    }

    printf("Current weather:\n");

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            print_weather(weather[y][x]);
        }
        printf("\n");
    }

    return 0;
}