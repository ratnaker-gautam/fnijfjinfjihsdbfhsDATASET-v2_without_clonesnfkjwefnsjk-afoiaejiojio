//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define NUM_CARS 10
#define ROAD_LENGTH 50
#define MAX_SPEED 5

typedef struct {
    int id;
    int position;
    int speed;
    int running;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t lock;

void* move_car(void* arg) {
    Car* car = (Car*)arg;
    while (car->running) {
        pthread_mutex_lock(&lock);
        car->position += car->speed;
        
        if (car->position >= ROAD_LENGTH) {
            car->position = ROAD_LENGTH - 1; 
            car->running = 0; // Stop the car once it reaches the end of the road
        }
        
        printf("Car %d is at position %d with speed %d\n", car->id, car->position, car->speed);
        pthread_mutex_unlock(&lock);
        
        // Randomize speed between 1 and MAX_SPEED
        car->speed = rand() % MAX_SPEED + 1;
        
        usleep(500000); // Simulate time passing for movement
    }
    return NULL;
}

void initialize_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        cars[i].speed = rand() % MAX_SPEED + 1;
        cars[i].running = 1;
    }
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_CARS];

    pthread_mutex_init(&lock, NULL);
    initialize_cars();

    // Create car threads
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_create(&threads[i], NULL, move_car, (void*)&cars[i]);
    }

    // Wait for all cars to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&lock);
    printf("All cars have reached the end of the road.\n");

    return 0;
}