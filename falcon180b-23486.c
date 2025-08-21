//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_CARS 100
#define ROAD_LENGTH 100
#define CAR_SPEED 1
#define GREEN_LIGHT_TIME 5
#define RED_LIGHT_TIME 3

typedef struct {
    int id;
    int position;
    int direction;
} Car;

Car cars[MAX_CARS];
int carCount = 0;

int road[ROAD_LENGTH];
int redLightCountdown = RED_LIGHT_TIME;

void initCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0;
        cars[i].direction = 1;
    }
}

void *carThread(void *arg) {
    int carId = *(int *) arg;
    Car *car = &cars[carId];

    while (1) {
        if (car->position == ROAD_LENGTH - 1) {
            printf("Car %d has reached the end of the road.\n", carId);
            pthread_exit(NULL);
        }

        if (redLightCountdown > 0) {
            printf("Car %d is waiting at the red light.\n", carId);
            sleep(1);
        } else {
            road[car->position] = carId;
            car->position++;

            if (car->direction == 1) {
                car->direction = -1;
            } else {
                car->direction = 1;
            }
        }
    }
}

void changeLight() {
    redLightCountdown = RED_LIGHT_TIME;
}

int main() {
    initCars();

    pthread_t threads[MAX_CARS];

    for (int i = 0; i < MAX_CARS; i++) {
        pthread_create(&threads[i], NULL, carThread, &i);
        printf("Car %d started.\n", i);
    }

    while (1) {
        changeLight();
        sleep(GREEN_LIGHT_TIME);
    }

    for (int i = 0; i < MAX_CARS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}