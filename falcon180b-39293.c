//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_PLANETS 8
#define PLANET_SPEED 5
#define SUN_SPEED 0
#define TIME_STEP 10

typedef struct {
    char name[20];
    int x, y, speed;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0, 0, SUN_SPEED},
    {"Venus", 0, 1, SUN_SPEED},
    {"Earth", 0, 2, SUN_SPEED},
    {"Mars", 0, 3, SUN_SPEED},
    {"Jupiter", 0, 4, SUN_SPEED},
    {"Saturn", 0, 5, SUN_SPEED},
    {"Uranus", 0, 6, SUN_SPEED},
    {"Neptune", 0, 7, SUN_SPEED}
};

void *movePlanet(void *param) {
    Planet *planet = param;
    while (1) {
        planet->x += planet->speed;
        planet->y = planet->x % 8;
        printf("Planet %s is at position (%d, %d)\n", planet->name, planet->x, planet->y);
        sleep(TIME_STEP);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_PLANETS];
    int i;

    for (i = 0; i < NUM_PLANETS; i++) {
        pthread_create(&threads[i], NULL, movePlanet, &planets[i]);
    }

    while (1) {
        printf("The solar system is rotating...\n");
        sleep(1000);
    }

    return 0;
}