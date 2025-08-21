//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_PLANETS 9
#define PLANET_SPEED 5
#define SUN_SPEED 0
#define TIME_PER_SECOND 1
#define TIME_PER_ORBIT (2 * 3.14159265358979323846)

typedef struct {
    int id;
    double x, y;
    double speed;
} Planet;

Planet planets[NUM_PLANETS] = {
    {1, 0, 0, PLANET_SPEED},
    {2, 1, 0, PLANET_SPEED},
    {3, 2, 0, PLANET_SPEED},
    {4, 3, 0, PLANET_SPEED},
    {5, 4, 0, PLANET_SPEED},
    {6, 5, 0, PLANET_SPEED},
    {7, 6, 0, PLANET_SPEED},
    {8, 7, 0, PLANET_SPEED},
    {9, 8, 0, PLANET_SPEED}
};

void *orbit(void *arg) {
    Planet *planet = arg;
    int id = planet->id;
    double speed = planet->speed;

    while (1) {
        double t = time(NULL) * TIME_PER_SECOND;
        double angle = t * speed;
        planet->x = (double)id * 50 + 400 + 50 * cos(angle);
        planet->y = 300 + 50 * sin(angle);
        usleep(16667); // 60fps
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_PLANETS];

    srand(time(NULL));

    for (int i = 0; i < NUM_PLANETS; i++) {
        Planet *planet = &planets[i];
        planet->x = (double)i * 50 + 400;
        planet->y = 300;
        pthread_create(&threads[i], NULL, orbit, planet);
    }

    while (1) {
        double t = time(NULL) * TIME_PER_SECOND;
        double angle = t * SUN_SPEED;
        planets[0].x = 400 + 50 * cos(angle);
        planets[0].y = 300 + 50 * sin(angle);
        usleep(16667); // 60fps
    }

    return 0;
}