//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_PLANETS 8
#define PLANET_SPEED_FACTOR 1.0
#define PLANET_SIZE_FACTOR 10.0

typedef struct {
    int id;
    double x, y;
    double vx, vy;
    double radius;
} Planet;

Planet planets[NUM_PLANETS];

void init_planets() {
    int i;
    for (i = 0; i < NUM_PLANETS; i++) {
        planets[i].id = i + 1;
        planets[i].x = (double)i * 50;
        planets[i].y = 0;
        planets[i].vx = 0;
        planets[i].vy = 0;
        planets[i].radius = PLANET_SIZE_FACTOR * (double)i;
    }
}

void draw_planet(int id) {
    int i;
    for (i = 0; i < NUM_PLANETS; i++) {
        if (planets[i].id == id) {
            printf("Planet %d: ", id);
            printf("x = %.2f, y = %.2f\n", planets[i].x, planets[i].y);
        }
    }
}

void move_planet(Planet *planet) {
    planet->x += planet->vx;
    planet->y += planet->vy;
}

void simulate_solar_system() {
    int i;
    for (i = 0; i < NUM_PLANETS; i++) {
        move_planet(&planets[i]);
    }
}

void *thread_func(void *arg) {
    int id = *(int *)arg;
    while (1) {
        draw_planet(id);
        sleep(1);
    }
    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_PLANETS];

    init_planets();

    for (i = 0; i < NUM_PLANETS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)&i);
    }

    while (1) {
        simulate_solar_system();
        sleep(1);
    }

    return 0;
}