//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define NUM_CARS 10
#define ROAD_LENGTH 50
#define SIMULATION_TIME 30 // in seconds

typedef struct {
    int id;
    int position;
    int speed;
} Car;

Car cars[NUM_CARS];

pthread_mutex_t road_mutex;

void* move_car(void* arg) {
    Car* car = (Car*)arg;

    for (int time = 0; time < SIMULATION_TIME; time++) {
        sleep(1); // simulates time passing

        pthread_mutex_lock(&road_mutex);
        
        // Move the car by its speed, clamped to the road length
        car->position += car->speed;
        if (car->position >= ROAD_LENGTH) {
            car->position = ROAD_LENGTH; // car has reached the end of the road
        }
        
        // Output car status
        printf("Car %d is at position %d\n", car->id, car->position);
        
        pthread_mutex_unlock(&road_mutex);
    }
    return NULL;
}

void* adjust_speed(void* arg) {
    for (int time = 0; time < SIMULATION_TIME; time++) {
        sleep(2); // adjust speed every 2 seconds
        pthread_mutex_lock(&road_mutex);

        // Randomly adjust speed of each car
        for (int i = 0; i < NUM_CARS; i++) {
            int adjustment = rand() % 3 - 1; // -1, 0, or +1 speed adjustment
            cars[i].speed += adjustment;

            // Clamp speed to a minimum of 1
            if (cars[i].speed < 1) {
                cars[i].speed = 1;
            }
        }

        pthread_mutex_unlock(&road_mutex);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t car_threads[NUM_CARS];
    pthread_t speed_thread;

    // Initialize road mutex
    pthread_mutex_init(&road_mutex, NULL);

    // Create cars with random initial positions and speeds
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0; // start from the beginning
        cars[i].speed = rand() % 5 + 1; // speed between 1 and 5
        pthread_create(&car_threads[i], NULL, move_car, (void*)&cars[i]);
    }
    
    // Create thread for adjusting speeds
    pthread_create(&speed_thread, NULL, adjust_speed, NULL);

    // Wait for all cars to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }
    
    // Wait for speed adjustment thread to finish
    pthread_join(speed_thread, NULL);

    // Clean up shared mutex
    pthread_mutex_destroy(&road_mutex);

    printf("Simulation complete. All cars have moved along the road!\n");
    return 0;
}