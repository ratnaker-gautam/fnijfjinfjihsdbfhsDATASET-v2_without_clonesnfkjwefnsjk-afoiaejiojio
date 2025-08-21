//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <semaphore.h>
#include <stdbool.h>

#define NUM_CARS 10
#define ROAD_LENGTH 100
#define MAX_SPEED 5
#define MIN_SPEED 1

typedef struct {
    int id;
    int position;
    int speed;
    bool finished;
    pthread_mutex_t *mutex;
    sem_t *road_sem;
} Car;

void *car_behavior(void *arg) {
    Car *car = (Car *)arg;

    while (!car->finished) {
        // move car
        pthread_mutex_lock(car->mutex);
        car->position += car->speed;
        if (car->position >= ROAD_LENGTH) {
            car->position = ROAD_LENGTH;
            car->finished = true;
        }
        printf("Car %d is at position %d\n", car->id, car->position);
        pthread_mutex_unlock(car->mutex);
        
        // simulate speed change
        car->speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;

        // sleep to simulate time taken to move
        usleep(100000); // sleep for 0.1 seconds
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t cars[NUM_CARS];
    Car car_data[NUM_CARS];
    pthread_mutex_t mutex;
    sem_t road_sem;
    
    pthread_mutex_init(&mutex, NULL);
    sem_init(&road_sem, 0, 1); // initialize semaphore

    // create cars
    for (int i = 0; i < NUM_CARS; i++) {
        car_data[i].id = i + 1;
        car_data[i].position = 0;
        car_data[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        car_data[i].finished = false;
        car_data[i].mutex = &mutex;
        car_data[i].road_sem = &road_sem;

        pthread_create(&cars[i], NULL, car_behavior, (void *)&car_data[i]);
    }

    // wait for all cars to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(cars[i], NULL);
    }

    // cleanup
    pthread_mutex_destroy(&mutex);
    sem_destroy(&road_sem);

    printf("All cars have finished their journey!\n");
    return 0;
}