//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_RAIN 10
#define MAX_THUNDER 3

enum {
    CLEAR = 0,
    CLOUDY = 1,
    RAINY = 2,
    THUNDERSTORM = 3
};

typedef struct {
    int x, y;
    int type;
} weather;

weather weather_map[HEIGHT][WIDTH];

void init_weather() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather_map[i][j].type = CLEAR;
        }
    }
}

void draw_weather(weather weather_map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (weather_map[i][j].type) {
                case CLEAR:
                    printf(".");
                    break;
                case CLOUDY:
                    printf("o");
                    break;
                case RAINY:
                    printf("*");
                    break;
                case THUNDERSTORM:
                    printf("! ");
                    break;
            }
        }
        printf("\n");
    }
}

void update_weather(weather weather_map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (weather_map[i][j].type) {
                case CLEAR:
                    if (rand() % 100 < 10) {
                        weather_map[i][j].type = CLOUDY;
                    }
                    break;
                case CLOUDY:
                    if (rand() % 100 < 30) {
                        weather_map[i][j].type = RAINY;
                    }
                    break;
                case RAINY:
                    if (rand() % 100 < 50) {
                        weather_map[i][j].type = THUNDERSTORM;
                    }
                    break;
                case THUNDERSTORM:
                    if (rand() % 100 < 80) {
                        weather_map[i][j].type = CLEAR;
                    }
                    break;
            }
        }
    }
}

int main() {
    init_weather();

    while (1) {
        draw_weather(weather_map);
        update_weather(weather_map);
        usleep(500000);
    }

    return 0;
}