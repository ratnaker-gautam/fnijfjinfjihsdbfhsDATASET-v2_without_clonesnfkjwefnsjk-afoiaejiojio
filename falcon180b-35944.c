//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_CARS 1000
#define ROAD_LENGTH 1000
#define SPEED_LIMIT 10

typedef struct {
    int id;
    int position;
    int speed;
} Car;

Car cars[MAX_CARS];
int num_cars = 0;

void *thread_car(void *param) {
    int id = *(int *)param;
    Car *car = &cars[id];

    while (car->position < ROAD_LENGTH) {
        car->position += car->speed;
        usleep(100000);  // 100ms delay
    }

    pthread_exit(0);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0;
        cars[i].speed = rand() % SPEED_LIMIT + 1;
        num_cars++;
    }

    pthread_t threads[num_cars];

    for (int i = 0; i < num_cars; i++) {
        pthread_create(&threads[i], NULL, thread_car, &i);
    }

    for (int i = 0; i < num_cars; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}