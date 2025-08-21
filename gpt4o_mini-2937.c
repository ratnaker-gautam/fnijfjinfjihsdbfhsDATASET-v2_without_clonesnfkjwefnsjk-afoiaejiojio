//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_CARS 10
#define NUM_LANES 2
#define MAX_SPEED 5
#define MIN_SPEED 1

typedef struct {
    int id;
    int lane;
    int speed;
    int distance;
    int is_running;
} Car;

Car cars[NUM_CARS];
sem_t lane_semaphore[NUM_LANES];

void *car_simulation(void *arg) {
    Car *car = (Car *)arg;
    while (car->is_running) {
        // Check lane availability
        sem_wait(&lane_semaphore[car->lane]);
        // Simulate car movement
        car->distance += car->speed;
        printf("Car %d in lane %d is at distance: %d\n", car->id, car->lane, car->distance);
        // Sleep to simulate time taken to travel
        usleep(1000000 / car->speed);
        sem_post(&lane_semaphore[car->lane]);
    }
    return NULL;
}

void initialize_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].distance = 0;
        cars[i].is_running = 1;
        pthread_t tid;
        pthread_create(&tid, NULL, car_simulation, &cars[i]);
    }
}

void terminate_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].is_running = 0;
    }
}

void setup_semaphores() {
    for (int i = 0; i < NUM_LANES; i++) {
        sem_init(&lane_semaphore[i], 0, 1);
    }
}

void cleanup_semaphores() {
    for (int i = 0; i < NUM_LANES; i++) {
        sem_destroy(&lane_semaphore[i]);
    }
}

int main() {
    // Initialize random number generator
    srand(time(NULL));
    
    setup_semaphores();
    initialize_cars();
    
    // Let the simulation run for a specified duration
    sleep(10);
    
    // Terminate all cars
    terminate_cars();
    
    // Wait for all threads to finish (not implemented here for simplicity)
    printf("Simulation complete. Cars terminated.\n");
    
    cleanup_semaphores();
    return 0;
}