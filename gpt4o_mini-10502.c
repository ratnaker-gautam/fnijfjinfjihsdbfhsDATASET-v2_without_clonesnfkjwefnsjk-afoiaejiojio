//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <semaphore.h>

#define MAX_CARS 50
#define NUM_LANES 3
#define SIM_TIME 30 // Simulation time in seconds

typedef struct {
    int id;
    int lane;
} Car;

Car cars[MAX_CARS];
sem_t lane_semaphores[NUM_LANES];
pthread_mutex_t mutex;

void* drive(void* arg) {
    Car* car = (Car*)arg;
    
    // Randomly select a duration to simulate driving
    int driving_time = rand() % 5 + 1; // Car drives for 1 to 5 seconds
    sleep(driving_time);

    printf("Car %d is attempting to enter lane %d.\n", car->id, car->lane);
    sem_wait(&lane_semaphores[car->lane]);
    
    printf("Car %d has entered lane %d.\n", car->id, car->lane);
    
    // Simulate driving in the lane
    sleep(2); // Car drives for 2 seconds in the lane

    printf("Car %d is leaving lane %d.\n", car->id, car->lane);
    sem_post(&lane_semaphores[car->lane]);
    
    return NULL;
}

void* traffic_simulation(void* arg) {
    time_t start_time = time(NULL);
    while (difftime(time(NULL), start_time) < SIM_TIME) {
        pthread_mutex_lock(&mutex);
        
        // Check how many cars are already running
        int active_cars = 0;
        for (int i = 0; i < NUM_LANES; i++) {
            active_cars += (sem_getvalue(&lane_semaphores[i], 0) == 0);
        }

        if (active_cars < MAX_CARS) {
            int car_id = rand() % MAX_CARS;
            int lane_choice = rand() % NUM_LANES;

            // Assign car to the chosen lane
            cars[car_id].id = car_id;
            cars[car_id].lane = lane_choice;
            pthread_t car_thread;
            pthread_create(&car_thread, NULL, drive, (void*)&cars[car_id]);
            pthread_detach(car_thread); // Detach thread to prevent memory leaks
        } else {
            printf("No more cars can be added. Maximum cars on lanes reached.\n");
        }

        pthread_mutex_unlock(&mutex);
        sleep(1); // Allow some time before attempting to add another car
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t traffic_thread;
    pthread_mutex_init(&mutex, NULL);

    // Initialize semaphores for each lane
    for (int i = 0; i < NUM_LANES; i++) {
        sem_init(&lane_semaphores[i], 0, 1); // Each lane starts with 1 slot available
    }
    
    pthread_create(&traffic_thread, NULL, traffic_simulation, NULL);
    pthread_join(traffic_thread, NULL);
    
    // Cleanup
    for (int i = 0; i < NUM_LANES; i++) {
        sem_destroy(&lane_semaphores[i]);
    }
    
    pthread_mutex_destroy(&mutex);
    return 0;
}