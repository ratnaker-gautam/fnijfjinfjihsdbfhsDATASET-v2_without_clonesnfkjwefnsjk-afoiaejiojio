//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 20

// Define the weather types
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define THUNDERSTORM 3

// Define the weather icons
#define SUN "☀"
#define CLOUD "☁"
#define RAINDROP "☔"
#define THUNDERBOLT "⚡"

// Define the weather colors
#define YELLOW "\033[33m"
#define GRAY "\033[37m"
#define BLUE "\033[34m"
#define RED "\033[31m"

void draw_weather(int weather, int x, int y) {
    switch (weather) {
        case SUNNY:
            printf(YELLOW "%c ", SUN);
            break;
        case CLOUDY:
            printf(GRAY "%c ", CLOUD);
            break;
        case RAINY:
            printf(BLUE "%c ", RAINDROP);
            break;
        case THUNDERSTORM:
            printf(RED "%c ", THUNDERBOLT);
            break;
    }
}

int main() {
    srand(time(NULL));

    int weather_map[HEIGHT][WIDTH] = {0};
    int x = 0, y = 0;
    int weather = SUNNY;
    int weather_duration = rand() % 5 + 1; // Random duration between 1 and 5 seconds

    for (int i = 0; i < weather_duration; i++) {
        system("clear"); // Clear the console

        for (int j = 0; j < HEIGHT; j++) {
            for (int k = 0; k < WIDTH; k++) {
                draw_weather(weather, k, j);
            }
        }

        printf("\n");

        usleep(200000); // Sleep for 200 milliseconds

        if (weather == SUNNY && rand() % 2 == 0) {
            weather = CLOUDY;
        } else if (weather == CLOUDY && rand() % 2 == 0) {
            weather = RAINY;
        } else if (weather == RAINY && rand() % 2 == 0) {
            weather = THUNDERSTORM;
        } else if (weather == THUNDERSTORM && rand() % 2 == 0) {
            weather = SUNNY;
        }
    }

    return 0;
}