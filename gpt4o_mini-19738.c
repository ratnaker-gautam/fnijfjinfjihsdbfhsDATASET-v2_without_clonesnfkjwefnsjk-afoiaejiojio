//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdbool.h>

#define NUM_CARS 10
#define ROAD_LENGTH 100
#define MAX_SPEED 5

typedef struct {
    int id;
    int position;
    int speed;
    bool has_crashed;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t road_mutex;

void* move_car(void* arg) {
    Car* car = (Car*)arg;

    while (!car->has_crashed && car->position < ROAD_LENGTH) {
        // Random speed for the car
        car->speed = rand() % MAX_SPEED + 1;

        pthread_mutex_lock(&road_mutex);
        car->position += car->speed;
        printf("Car %d is at position %d with speed %d\n", car->id, car->position, car->speed);
        pthread_mutex_unlock(&road_mutex);

        usleep(100000); // Simulate time taken to move
    }

    if (car->position >= ROAD_LENGTH) {
        printf("Car %d has reached the end of the road!\n", car->id);
    } else {
        car->has_crashed = true;
        printf("Car %d has crashed!\n", car->id);
    }

    return NULL;
}

void* check_collisions(void* arg) {
    while (true) {
        pthread_mutex_lock(&road_mutex);
        
        for (int i = 0; i < NUM_CARS; i++) {
            if (!cars[i].has_crashed) {
                for (int j = i + 1; j < NUM_CARS; j++) {
                    if (!cars[j].has_crashed && abs(cars[i].position - cars[j].position) < 5) {
                        cars[i].has_crashed = true;
                        cars[j].has_crashed = true;
                        printf("Collision detected! Car %d and Car %d have crashed!\n", cars[i].id, cars[j].id);
                    }
                }
            }
        }

        pthread_mutex_unlock(&road_mutex);
        usleep(50000); // Check for collisions every 50 milliseconds
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_mutex_init(&road_mutex, NULL);
    pthread_t threads[NUM_CARS];
    
    // Initialize cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0;
        cars[i].speed = 0;
        cars[i].has_crashed = false;
    }

    // Create threads for each car
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_create(&threads[i], NULL, move_car, (void*)&cars[i]);
    }

    // Create a thread to check for collisions
    pthread_t collision_thread;
    pthread_create(&collision_thread, NULL, check_collisions, NULL);

    // Wait for all car threads to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Ensure the collision thread can be terminated
    pthread_cancel(collision_thread);
    pthread_join(collision_thread, NULL);
    pthread_mutex_destroy(&road_mutex);

    printf("Traffic simulation finished.\n");
    return 0;
}