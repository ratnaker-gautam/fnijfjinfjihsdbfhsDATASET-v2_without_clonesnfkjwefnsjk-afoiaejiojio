//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLOUDS 1000
#define MAX_RAIN 1000
#define MAX_LIGHTNING 1000

struct Cloud {
    int x, y, size;
    int rain;
};

struct Lightning {
    int x, y;
};

void initClouds(struct Cloud clouds[]) {
    for (int i = 0; i < MAX_CLOUDS; i++) {
        clouds[i].x = rand() % 1000;
        clouds[i].y = rand() % 1000;
        clouds[i].size = rand() % 100 + 1;
        clouds[i].rain = 0;
    }
}

void initLightning(struct Lightning lightning[]) {
    for (int i = 0; i < MAX_LIGHTNING; i++) {
        lightning[i].x = 0;
        lightning[i].y = 0;
    }
}

void simulateWeather(int day, struct Cloud clouds[], struct Lightning lightning[], int *rain) {
    for (int i = 0; i < MAX_CLOUDS; i++) {
        if (clouds[i].rain == 1) {
            *rain += 1;
        }
        clouds[i].size += 1;
        if (clouds[i].size > 100) {
            clouds[i].size = rand() % 100 + 1;
            clouds[i].rain = 1;
        } else {
            clouds[i].rain = 0;
        }
    }

    for (int i = 0; i < MAX_LIGHTNING; i++) {
        if (lightning[i].x == 0 && lightning[i].y == 0) {
            lightning[i].x = rand() % 1000;
            lightning[i].y = rand() % 1000;
        }
    }

    if (day % 10 == 0) {
        for (int i = 0; i < MAX_CLOUDS; i++) {
            if (clouds[i].rain == 0) {
                clouds[i].rain = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    struct Cloud clouds[MAX_CLOUDS];
    struct Lightning lightning[MAX_LIGHTNING];
    int rain = 0;

    initClouds(clouds);
    initLightning(lightning);

    for (int day = 1; day <= 30; day++) {
        simulateWeather(day, clouds, lightning, &rain);
        printf("Day %d: %d units of rain\n", day, rain);
        rain = 0;
    }

    return 0;
}