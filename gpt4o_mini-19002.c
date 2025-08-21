//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define ROAD_LENGTH 50
#define NUM_CARS 5
#define MAX_SPEED 2

typedef struct {
    int id;
    int position;
    int speed;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t road_mutex = PTHREAD_MUTEX_INITIALIZER;

void* move_car(void* arg) {
    Car* car = (Car*)arg;
    
    while (1) {
        pthread_mutex_lock(&road_mutex);
        
        // Move car according to its speed
        car->position += car->speed;

        // Check for boundaries
        if (car->position >= ROAD_LENGTH) {
            car->position = ROAD_LENGTH - 1; // Keeps the car within bounds
        }

        // Print the road status
        printf("Car %d: ", car->id);
        for (int i = 0; i < ROAD_LENGTH; i++) {
            if (i == car->position) {
                printf("C ");
            } else {
                printf(". ");
            }
        }
        printf("\n");

        pthread_mutex_unlock(&road_mutex);
        usleep(500000); // Sleep for half a second
    }
    return NULL;
}

void* adjust_speed(void* arg) {
    while (1) {
        pthread_mutex_lock(&road_mutex);

        for (int i = 0; i < NUM_CARS; i++) {
            if (cars[i].position > 0 && rand() % 2) {
                cars[i].speed = rand() % (MAX_SPEED + 1); // Adjust speed randomly between 0 and MAX_SPEED
                printf("Car %d adjusts speed to %d\n", cars[i].id, cars[i].speed);
            }
        }

        pthread_mutex_unlock(&road_mutex);
        usleep(1000000); // Sleep for one second
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Initialize cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0; // Start position
        cars[i].speed = rand() % (MAX_SPEED + 1); // Random initial speed
    }

    pthread_t car_threads[NUM_CARS];
    pthread_t speed_thread;

    // Create car threads
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_create(&car_threads[i], NULL, move_car, (void*)&cars[i]);
    }

    // Create speed adjustment thread
    pthread_create(&speed_thread, NULL, adjust_speed, NULL);

    // Wait for car threads to finish (they won't in this simulation)
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }
    pthread_join(speed_thread, NULL);

    pthread_mutex_destroy(&road_mutex);
    return 0;
}