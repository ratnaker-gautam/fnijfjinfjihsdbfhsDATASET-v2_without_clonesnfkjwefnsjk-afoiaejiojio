//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000
#define MAX_LIGHTS 100

typedef struct {
    int roadId;
    int speed;
    int position;
    int nextRoad;
} Car;

typedef struct {
    int roadId;
    int state;
    int timer;
} Light;

int roads[MAX_ROADS];
int lights[MAX_LIGHTS];
Car cars[MAX_CARS];

void init() {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i] = rand() % 2;
    }

    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i] = rand() % 3;
    }

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].roadId = rand() % MAX_ROADS;
        cars[i].speed = rand() % 10 + 1;
        cars[i].position = 0;
        cars[i].nextRoad = -1;
    }
}

void updateCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].position < roads[cars[i].roadId]) {
            cars[i].position++;
        } else {
            int nextRoad = -1;

            if (roads[cars[i].roadId] == 1) {
                nextRoad = rand() % 2;
            } else {
                nextRoad = 1 - rand() % 2;
            }

            cars[i].nextRoad = nextRoad;
        }
    }
}

void updateLights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i] == 1) {
            lights[i] = 2;
        } else if (lights[i] == 2) {
            lights[i] = 3;
        } else {
            lights[i] = 1;
        }
    }
}

void printCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].roadId >= 0) {
            printf("Car %d is on road %d at position %d\n", i, cars[i].roadId, cars[i].position);
        }
    }
}

void printLights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i] == 1) {
            printf("Light %d is green\n", i);
        } else if (lights[i] == 2) {
            printf("Light %d is yellow\n", i);
        } else {
            printf("Light %d is red\n", i);
        }
    }
}

int main() {
    srand(time(NULL));
    init();

    while (1) {
        updateCars();
        updateLights();

        printf("Cars:\n");
        printCars();

        printf("\nLights:\n");
        printLights();

        printf("\n");
        fflush(stdout);

        usleep(100000);
    }

    return 0;
}