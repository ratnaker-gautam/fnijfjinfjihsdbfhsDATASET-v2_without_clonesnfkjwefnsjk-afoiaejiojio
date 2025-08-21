//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_ROADS 4
#define NUM_CARS 20
#define DELAY_TIME 1000

typedef struct car {
    int id;
    int current_road;
    int next_road;
    int delay;
} Car;

typedef struct road {
    int id;
    pthread_mutex_t lock;
    Car cars[NUM_CARS];
} Road;

Road roads[NUM_ROADS];

void *car_thread(void *arg) {
    Car *car = (Car *) arg;

    pthread_mutex_lock(&roads[car->current_road].lock);
    printf("Car %d enters road %d\n", car->id, car->current_road);
    pthread_mutex_unlock(&roads[car->current_road].lock);

    usleep(car->delay);

    pthread_mutex_lock(&roads[car->next_road].lock);
    printf("Car %d leaves road %d and enters road %d\n", car->id, car->current_road, car->next_road);
    pthread_mutex_unlock(&roads[car->next_road].lock);

    return NULL;
}

int main() {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < NUM_ROADS; i++) {
        roads[i].id = i;
        pthread_mutex_init(&roads[i].lock, NULL);
    }

    for (i = 0; i < NUM_CARS; i++) {
        Car car;
        car.id = i;
        car.current_road = rand() % NUM_ROADS;
        car.next_road = (car.current_road + 1) % NUM_ROADS;
        car.delay = rand() % DELAY_TIME;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, car_thread, &car);
    }

    for (i = 0; i < NUM_ROADS; i++) {
        pthread_mutex_destroy(&roads[i].lock);
    }

    return 0;
}