//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <semaphore.h>

#define NUM_CARS 20
#define ROAD_LENGTH 50
#define MAX_SPEED 5

typedef struct {
    int id;
    int speed;
    int position;
    int alive;
} Car;

Car cars[NUM_CARS];
sem_t road_lock;

void* move_car(void* arg) {
    Car* car = (Car*)arg;
    while (car->alive) {
        sem_wait(&road_lock);
        
        // Move the car according to its speed
        car->position += car->speed;
        
        // If the car reaches the end of the road, mark it as not alive
        if (car->position >= ROAD_LENGTH) {
            car->position = ROAD_LENGTH;
            car->alive = 0; // The car has reached the end
        }

        printf("Car %d moving: position %d\n", car->id, car->position);
        sem_post(&road_lock);
        
        // Sleep for a bit to simulate time passing
        usleep(100000); // 0.1 seconds
    }
    return NULL;
}

void initialize_cars() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].speed = rand() % MAX_SPEED + 1; // Speed between 1 and MAX_SPEED
        cars[i].position = 0;
        cars[i].alive = 1;
    }
}

int main() {
    pthread_t car_threads[NUM_CARS];

    // Initialize the semaphore for road
    sem_init(&road_lock, 0, 1);

    // Initialize cars with random attributes
    initialize_cars();

    // Create threads for each car
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_create(&car_threads[i], NULL, move_car, (void*)&cars[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }

    // Cleanup
    sem_destroy(&road_lock);
    printf("Traffic simulation completed!\n");

    return 0;
}