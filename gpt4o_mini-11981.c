//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 20
#define NUM_CARS 5
#define NUM_ITERATIONS 25

typedef struct {
    int id;
    int position;
    int speed;
} Car;

char road[ROAD_LENGTH];

void* car_movement(void* arg) {
    Car* car = (Car*)arg;
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        road[car->position] = ' ';  // Clear the current position of the car
        
        // Update position based on speed
        car->position += car->speed;
        
        // Restrict to road length
        if (car->position >= ROAD_LENGTH) {
            car->position = ROAD_LENGTH - 1;
        }

        road[car->position] = 'A' + car->id;  // Mark the car's position on the road
        
        // Print the current state of the road
        printf("Iteration %d: ", i);
        for (int j = 0; j < ROAD_LENGTH; j++) {
            putchar(road[j]);
        }
        putchar('\n');

        // Sleep for a second to simulate time passing
        sleep(1);
    }
    return NULL;
}

void initialize_road() {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = ' ';  // Empty road
    }
}

int main() {
    pthread_t threads[NUM_CARS];
    Car cars[NUM_CARS];

    srand(time(NULL));

    initialize_road();

    // Initialize cars with random speeds
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0;  // Start at the beginning of the road
        cars[i].speed = rand() % 3 + 1;  // Random speed between 1 and 3
        pthread_create(&threads[i], NULL, car_movement, &cars[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Traffic simulation finished.\n");
    return 0;
}