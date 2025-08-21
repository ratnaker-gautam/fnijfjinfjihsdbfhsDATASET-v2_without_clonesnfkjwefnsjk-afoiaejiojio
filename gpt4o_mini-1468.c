//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_CARS 5
#define ROAD_LENGTH 10
#define MAX_SPEED 3
#define MIN_SPEED 1

typedef struct {
    int id;
    int position;
    int speed;
    int direction; // 1 for right, -1 for left
    pthread_mutex_t *mutex;
} Car;

void* move_car(void* arg) {
    Car* car = (Car*)arg;

    while (1) {
        // Randomly change speed
        car->speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;

        // Move the car
        pthread_mutex_lock(car->mutex);
        
        // Update position based on speed and direction
        car->position += car->speed * car->direction;

        // Check boundaries
        if (car->position >= ROAD_LENGTH) {
            car->position = ROAD_LENGTH - 1;
            car->direction = -1; // turn around
        } else if (car->position < 0) {
            car->position = 0;
            car->direction = 1; // turn around
        }

        // Log position
        printf("Car %d is at position %d moving %s at speed %d\n", 
                car->id, car->position, 
                car->direction == 1 ? "right" : "left", 
                car->speed);

        pthread_mutex_unlock(car->mutex);
        
        // Sleep for a moment to simulate time passing
        usleep(500000); // 0.5 second
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_CARS];
    Car cars[NUM_CARS];
    pthread_mutex_t mutex;

    // Initialize random number generator
    srand(time(NULL));

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Create cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = rand() % ROAD_LENGTH; // Random initial position
        cars[i].speed = MIN_SPEED; // Initial speed
        cars[i].direction = (rand() % 2) ? 1 : -1; // Random direction
        cars[i].mutex = &mutex;

        // Create a thread for each car
        pthread_create(&threads[i], NULL, move_car, (void*)&cars[i]);
    }

    // Let the simulation run for a while
    sleep(10); // Run for 10 seconds

    // Signal threads to finish (not implemented, just for example)
    // In a real program, we'd want a better way to end threads, e.g. a shared variable.
    
    // Exit
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_cancel(threads[i]); // Cleans up the threads (not a safe mechanism)
    }

    // Wait for all threads to finish (not implemented)
    // pthread_join(threads[i], NULL);

    // Cleanup
    pthread_mutex_destroy(&mutex);
    
    printf("Traffic simulation ended.\n");
    return 0;
}