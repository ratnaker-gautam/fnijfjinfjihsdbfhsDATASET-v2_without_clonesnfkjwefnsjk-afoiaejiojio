//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_RAIN 15
#define MAX_CLOUDS 30

char weather[HEIGHT][WIDTH];
int rain[HEIGHT];
int clouds[HEIGHT];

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

void simulate_rain() {
    for (int i = 0; i < HEIGHT; i++) {
        rain[i]++;
        if (rain[i] >= MAX_RAIN) {
            rain[i] = 0;
            for (int j = 0; j < WIDTH; j++) {
                weather[i][j] = '~';
            }
        }
    }
}

void simulate_clouds() {
    for (int i = 0; i < HEIGHT; i++) {
        clouds[i]++;
        if (clouds[i] >= MAX_CLOUDS) {
            clouds[i] = 0;
            for (int j = 0; j < WIDTH; j++) {
                weather[i][j] = '^';
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_weather();

    while (1) {
        system("clear");
        draw_weather();

        simulate_rain();
        simulate_clouds();

        usleep(100000);
    }

    return 0;
}