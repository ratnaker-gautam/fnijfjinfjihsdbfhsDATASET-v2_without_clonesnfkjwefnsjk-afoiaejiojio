//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_ROADS 4
#define NUM_LANES 3
#define NUM_VEHICLES 10
#define MAX_DELAY 5
#define SPEED_LIMIT 10

typedef struct {
    int id;
    int road;
    int lane;
    int speed;
    int delay;
} Vehicle;

Vehicle vehicles[NUM_VEHICLES];

void *traffic(void *arg) {
    int i = *(int *) arg;
    int road = vehicles[i].road;
    int lane = vehicles[i].lane;
    int speed = vehicles[i].speed;
    int delay = vehicles[i].delay;

    printf("Vehicle %d enters road %d at lane %d with speed %d\n", i, road, lane, speed);

    for (int j = 0; j < delay; j++) {
        printf("Vehicle %d is delayed for %d seconds\n", i, j);
        sleep(1);
    }

    for (int j = 0; j < road; j++) {
        printf("Vehicle %d moves forward one lane\n", i);
        sleep(1);
    }

    printf("Vehicle %d exits road %d\n", i, road);
    pthread_exit(0);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].road = rand() % NUM_ROADS;
        vehicles[i].lane = rand() % NUM_LANES;
        vehicles[i].speed = rand() % SPEED_LIMIT + 1;
        vehicles[i].delay = rand() % MAX_DELAY;
    }

    pthread_t threads[NUM_VEHICLES];

    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_create(&threads[i], NULL, traffic, &i);
    }

    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}