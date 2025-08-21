//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define DAY_LENGTH 5
#define NIGHT_LENGTH 19

enum {
    SUN = 1,
    CLOUD = 2,
    RAIN = 3,
    THUNDERSTORM = 4
};

void init_weather() {
    srand(time(NULL));
}

void draw_weather(int weather[HEIGHT][WIDTH], int day_night) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (weather[i][j] == SUN) {
                printf(". ");
            } else if (weather[i][j] == CLOUD) {
                printf(" o ");
            } else if (weather[i][j] == RAIN) {
                printf(" * ");
            } else if (weather[i][j] == THUNDERSTORM) {
                printf(" @ ");
            }
        }
        printf("\n");
    }
}

int main() {
    int weather[HEIGHT][WIDTH];
    init_weather();

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            weather[i][j] = rand() % 5;
        }
    }

    while (1) {
        system("clear");
        draw_weather(weather, 0);
        usleep(100000);
        system("clear");
        draw_weather(weather, 1);
        usleep(100000);
    }

    return 0;
}