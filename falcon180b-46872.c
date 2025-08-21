//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_PLANETS 9
#define DAY 24*60*60

typedef struct {
    char name[20];
    float distance;
    float velocity;
    float position;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 57.9e6, 47.4e3, 0},
    {"Venus", 108.2e6, 35.0e3, 0},
    {"Earth", 149.6e6, 29.8e3, 0},
    {"Mars", 227.9e6, 24.1e3, 0},
    {"Jupiter", 778.6e6, 13.1e3, 0},
    {"Saturn", 1427e6, 9.6e3, 0},
    {"Uranus", 2871e6, 6.8e3, 0},
    {"Neptune", 4498e6, 5.4e3, 0},
    {"Pluto", 5906e6, 4.7e3, 0}
};

void *update_planet_position(void *arg) {
    int i = *(int *)arg;
    while(1) {
        planets[i].position += planets[i].velocity * 1000; // update position in milliseconds
        if(planets[i].position > (DAY * planets[i].distance)) {
            planets[i].position -= DAY * planets[i].distance; // reset position after one day
        }
        sleep(1); // sleep for 1 millisecond
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_PLANETS];
    int i;

    srand(time(NULL));

    for(i=0; i<NUM_PLANETS; i++) {
        planets[i].velocity = (float)rand() / RAND_MAX * 1000; // random velocity between 0 and 1000
        printf("Planet %s has a velocity of %f m/s\n", planets[i].name, planets[i].velocity);
        pthread_create(&threads[i], NULL, update_planet_position, (void *)&i);
    }

    while(1) {
        sleep(1);
    }

    return 0;
}