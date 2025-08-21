//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define DROPS 100

enum {
    CLEAR = 0,
    CLOUDY = 1,
    RAINY = 2
};

typedef struct {
    int x, y;
    int state;
} Cell;

void init(Cell *weather, int state) {
    for (int i = 0; i < DROPS; i++) {
        weather[i].state = state;
    }
}

void printWeather(Cell *weather) {
    for (int i = 0; i < DROPS; i++) {
        if (weather[i].state == CLEAR) {
            printf(".");
        } else if (weather[i].state == CLOUDY) {
            printf("o");
        } else if (weather[i].state == RAINY) {
            printf("*");
        }
    }
    printf("\n");
}

int main() {
    srand(time(0));

    Cell weather[DROPS];
    init(weather, CLEAR);

    int state = CLEAR;
    int count = 0;

    while (1) {
        system("clear");
        printWeather(weather);

        if (state == CLEAR) {
            if (count % 10 == 0) {
                state = CLOUDY;
                count = 0;
            } else {
                count++;
            }
        } else if (state == CLOUDY) {
            if (count % 5 == 0) {
                state = RAINY;
                count = 0;
            } else {
                count++;
            }
        } else if (state == RAINY) {
            if (count % 3 == 0) {
                state = CLEAR;
                count = 0;
            } else {
                count++;
            }
        }

        usleep(100000);
    }

    return 0;
}