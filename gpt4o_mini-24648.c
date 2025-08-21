//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define NUM_LANES 4
#define CARS_PER_LANE 5
#define SIMULATION_TIME 30 

sem_t lanes[NUM_LANES];

void* car_movement(void* lane_num) {
    int lane = *(int*)lane_num;
    
    for (int i = 0; i < CARS_PER_LANE; i++) {
        sem_wait(&lanes[lane]);
        
        printf("Car %d is passing through lane %d\n", i + 1, lane + 1);
        sleep(rand() % 3 + 1); // Simulate time taken to pass
        printf("Car %d has passed through lane %d\n", i + 1, lane + 1);
        
        sem_post(&lanes[lane]);
        sleep(rand() % 2 + 1); // Simulate a delay before next car
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_LANES];
    int lane_nums[NUM_LANES];
    
    srand(time(NULL));

    // Initialize semaphores for each lane
    for (int i = 0; i < NUM_LANES; i++) {
        sem_init(&lanes[i], 0, 1); // Only one car can pass each lane at a time
        lane_nums[i] = i; // Store lane number for threads
    }

    // Start simulation
    printf("Traffic flow simulation started!\n");

    for (int i = 0; i < NUM_LANES; i++) {
        pthread_create(&threads[i], NULL, car_movement, (void*)&lane_nums[i]);
    }

    // Run the simulation for a designated time
    sleep(SIMULATION_TIME);

    // Clean up
    for (int i = 0; i < NUM_LANES; i++) {
        pthread_cancel(threads[i]); // Cancel threads
        pthread_join(threads[i], NULL); // Wait for threads to finish
        sem_destroy(&lanes[i]); // Destroy semaphores
    }

    printf("Traffic flow simulation ended!\n");
    return 0;
}