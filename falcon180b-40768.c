//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 60
#define DROPS 500
#define DROP_SPEED 1

void draw_weather(char weather[HEIGHT][WIDTH], int rain_intensity) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (weather[i][j] == 'C') {
                printf("\033[1;34m%c\033[0m", weather[i][j]);
            } else if (weather[i][j] == 'S') {
                printf("\033[1;33m%c\033[0m", weather[i][j]);
            } else if (weather[i][j] == 'R') {
                printf("\033[1;31m%c\033[0m", weather[i][j]);
            } else {
                printf("%c", weather[i][j]);
            }
        }
        printf("\n");
    }
}

void simulate_rain(char weather[HEIGHT][WIDTH], int rain_intensity) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (weather[i][j] == 'R') {
                if (rand() % 2 == 0) {
                    weather[i][j] = '.';
                }
            } else if (weather[i][j] == '.' && rain_intensity > 0) {
                weather[i][j] = 'R';
                rain_intensity--;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    char weather[HEIGHT][WIDTH] = { { 'C' } };
    int rain_intensity = DROP_SPEED;

    while (1) {
        system("clear");
        draw_weather(weather, rain_intensity);
        usleep(100000);

        simulate_rain(weather, rain_intensity);
    }

    return 0;
}