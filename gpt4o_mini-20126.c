//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define ROAD_LENGTH 50
#define NUM_CARS 10
#define MAX_SPEED 5
#define MIN_SPEED 1
#define SIMULATION_TIME 30

typedef struct {
    int id;
    int position;
    int speed;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t road_mutex;

void* move_car(void* arg) {
    Car* car = (Car*)arg;
    
    for (int i = 0; i < SIMULATION_TIME; i++) {
        pthread_mutex_lock(&road_mutex);
        
        // Update speed randomly between MIN_SPEED and MAX_SPEED
        car->speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        
        // Move the car forward up to its speed
        car->position += car->speed;
        
        // Ensure the car doesn't move beyond the road length
        if (car->position >= ROAD_LENGTH) {
            car->position = ROAD_LENGTH - 1; // Stop at the end of the road
            printf("Car %d has reached the end of the road!\n", car->id);
        }

        // Print the road with the car's position
        for (int j = 0; j < ROAD_LENGTH; j++) {
            if (j == car->position) {
                printf("C");
            } else {
                printf("-");
            }
        }
        printf("  (Car %d | Speed: %d)\n", car->id, car->speed);

        pthread_mutex_unlock(&road_mutex);
        sleep(1); // Simulate one time step
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t car_threads[NUM_CARS];

    // Initialize mutex
    pthread_mutex_init(&road_mutex, NULL);
    
    // Initialize and create threads for each car
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0; // Start at the beginning
        cars[i].speed = 0; // Initial speed
        pthread_create(&car_threads[i], NULL, move_car, (void*)&cars[i]);
    }
    
    // Join all threads
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&road_mutex);
    return 0;
}