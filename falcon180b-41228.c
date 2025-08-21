//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_CARS 100
#define ROAD_LENGTH 100
#define SPEED_LIMIT 10
#define DELAY_TIME (1000 / SPEED_LIMIT)

typedef struct {
    int id;
    int position;
    int direction;
} Car;

Car cars[MAX_CARS];
int num_cars;

int road[ROAD_LENGTH];

sem_t mutex;

void initialize() {
    srand(time(NULL));
    num_cars = rand() % MAX_CARS + 1;
    for (int i = 0; i < num_cars; i++) {
        cars[i].id = i;
        cars[i].position = 0;
        cars[i].direction = 1;
    }
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = 0;
    }
    sem_init(&mutex, 0, 1);
}

void move_car(int car_id) {
    Car *car = &cars[car_id];
    int next_position = car->position + (car->direction * DELAY_TIME);
    if (next_position < ROAD_LENGTH) {
        if (road[next_position] == 0) {
            road[next_position] = car_id + 1;
            car->position = next_position;
        } else {
            car->direction = -1;
        }
    } else {
        car->direction = -1;
    }
}

void *car_thread(void *arg) {
    int car_id = *(int *) arg;
    while (1) {
        sem_wait(&mutex);
        move_car(car_id);
        sem_post(&mutex);
        usleep(DELAY_TIME);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    initialize();
    pthread_t threads[num_cars];
    for (int i = 0; i < num_cars; i++) {
        pthread_create(&threads[i], NULL, car_thread, &i);
    }
    for (int i = 0; i < num_cars; i++) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}