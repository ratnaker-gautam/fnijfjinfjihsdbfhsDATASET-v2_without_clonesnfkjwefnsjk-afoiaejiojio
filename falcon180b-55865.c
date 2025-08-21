//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_ROADS 4
#define NUM_CARS 20
#define MAX_DELAY 5

typedef struct {
    int id;
    int road;
    int position;
    int delay;
} Car;

void *carThread(void *arg) {
    Car *car = (Car *) arg;
    int i;

    for (i = 0; i < car->delay; i++) {
        printf("Car %d waiting at road %d\n", car->id, car->road);
        sleep(1);
    }

    printf("Car %d entering road %d at position %d\n", car->id, car->road, car->position);
    sleep(1);

    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[NUM_CARS];
    Car cars[NUM_CARS];

    srand(time(NULL));

    for (i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].road = rand() % NUM_ROADS;
        cars[i].position = rand() % 10;
        cars[i].delay = rand() % MAX_DELAY + 1;

        pthread_create(&threads[i], NULL, carThread, &cars[i]);
    }

    for (i = 0; i < NUM_CARS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}