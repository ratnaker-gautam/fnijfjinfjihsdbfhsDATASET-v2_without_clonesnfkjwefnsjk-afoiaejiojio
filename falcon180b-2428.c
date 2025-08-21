//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_RAINDROPS 500
#define MAX_LIGHTNING 50

typedef struct {
    int x, y;
    int dx, dy;
    int age;
    int lifespan;
} Raindrop;

typedef struct {
    int x, y;
    int age;
    int lifespan;
} Lightning;

int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void init_weather(Raindrop* raindrops, Lightning* lightnings) {
    for (int i = 0; i < MAX_RAINDROPS; i++) {
        raindrops[i].x = rand_int(0, WIDTH);
        raindrops[i].y = -10;
        raindrops[i].dx = rand_int(-5, 5);
        raindrops[i].dy = rand_int(5, 10);
        raindrops[i].age = 0;
        raindrops[i].lifespan = rand_int(50, 100);
    }

    for (int i = 0; i < MAX_LIGHTNING; i++) {
        lightnings[i].x = rand_int(0, WIDTH);
        lightnings[i].y = -10;
        lightnings[i].age = 0;
        lightnings[i].lifespan = rand_int(500, 1000);
    }
}

void draw_weather(Raindrop* raindrops, Lightning* lightnings, int weather_type) {
    system("clear");

    for (int i = 0; i < MAX_RAINDROPS; i++) {
        if (raindrops[i].age > 0) {
            if (raindrops[i].age == 1) {
                printf("\033[1;34m*\033[0m");
            } else {
                printf("\033[1;36m*\033[0m");
            }
        }
    }

    for (int i = 0; i < MAX_LIGHTNING; i++) {
        if (lightnings[i].age > 0) {
            printf("\033[1;33m%c\033[0m", 202);
        }
    }

    printf("\n");

    if (weather_type == 1) {
        printf("It's raining outside.\n");
    } else {
        printf("There's a thunderstorm.\n");
    }
}

int main() {
    srand(time(NULL));

    Raindrop raindrops[MAX_RAINDROPS];
    Lightning lightnings[MAX_LIGHTNING];

    init_weather(raindrops, lightnings);

    int weather_type = rand_int(1, 2);

    while (1) {
        draw_weather(raindrops, lightnings, weather_type);

        for (int i = 0; i < MAX_RAINDROPS; i++) {
            if (raindrops[i].age > 0) {
                raindrops[i].age++;

                if (raindrops[i].age >= raindrops[i].lifespan) {
                    raindrops[i].age = 0;
                }
            }
        }

        for (int i = 0; i < MAX_LIGHTNING; i++) {
            if (lightnings[i].age > 0) {
                lightnings[i].age++;

                if (lightnings[i].age >= lightnings[i].lifespan) {
                    lightnings[i].age = 0;
                }
            }
        }

        usleep(100000);
    }

    return 0;
}