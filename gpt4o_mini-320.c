//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
#include <time.h>

#define NUM_CARS 10
#define NUM_LANES 2
#define TOTAL_DURATION 60  // total simulation time in seconds

typedef struct {
    int id;
    int lane;
} Car;

sem_t lane_semaphore[NUM_LANES];
Car cars[NUM_CARS];

void* car_simulation(void* arg) {
    Car* car = (Car*)arg;
    int driving_time;
    
    // Simulate the driving behavior
    while (1) {
        // Randomly choose a driving time within 1 to 10 seconds
        driving_time = rand() % 10 + 1;
        printf("Car %d is waiting to enter lane %d.\n", car->id, car->lane);
        
        // Attempt to enter the lane
        sem_wait(&lane_semaphore[car->lane]);
        printf("Car %d has entered lane %d. Driving for %d seconds.\n", car->id, car->lane, driving_time);
        
        // Simulate driving
        sleep(driving_time);
        
        // Exiting the lane
        printf("Car %d is leaving lane %d after driving for %d seconds.\n", car->id, car->lane, driving_time);
        sem_post(&lane_semaphore[car->lane]);

        // Sleep for a random time before attempting to enter the lane again
        sleep(rand() % 5 + 1);
    }
    
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_CARS];
    
    // Initialize semaphores for each lane
    for (int i = 0; i < NUM_LANES; i++) {
        sem_init(&lane_semaphore[i], 0, 1); // Initialize with a value of 1
    }

    // Create car threads
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].lane = rand() % NUM_LANES; // Assign a random lane between 0 and NUM_LANES-1
        pthread_create(&threads[i], NULL, car_simulation, (void*)&cars[i]);
    }

    // Let the simulation run for TOTAL_DURATION seconds
    sleep(TOTAL_DURATION);

    // Terminate the car threads
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_cancel(threads[i]);
    }

    // Cleanup semaphores
    for (int i = 0; i < NUM_LANES; i++) {
        sem_destroy(&lane_semaphore[i]);
    }

    printf("Traffic flow simulation ended after %d seconds.\n", TOTAL_DURATION);

    return 0;
}