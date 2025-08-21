//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define NUM_CARS 10
#define NUM_LANES 4
#define SLEEP_TIME 1

typedef struct {
    int lane_id;
    int cars_count;
} Lane;

Lane lanes[NUM_LANES];
pthread_mutex_t lane_mutex[NUM_LANES];

void* car_arrival(void* arg) {
    int lane_id = *((int*) arg);
    int cars_in_lane = 0;

    while (cars_in_lane < NUM_CARS) {
        sleep(rand() % SLEEP_TIME + 1);
        
        // Lock the lane
        pthread_mutex_lock(&lane_mutex[lane_id]);

        if (lanes[lane_id].cars_count < NUM_CARS) {
            lanes[lane_id].cars_count++;
            cars_in_lane++;
            printf("Car arrived in Lane %d. Total cars: %d\n", lane_id + 1, lanes[lane_id].cars_count);
        }

        // Unlock the lane
        pthread_mutex_unlock(&lane_mutex[lane_id]);
    }

    return NULL;
}

void* traffic_light_controller() {
    while (true) {
        for (int i = 0; i < NUM_LANES; i++) {
            sleep(2); // Change light every 2 seconds
            
            pthread_mutex_lock(&lane_mutex[i]);
            printf("Traffic light for Lane %d is GREEN.\n", i + 1);
            sleep(1); // Green light duration
            
            if (lanes[i].cars_count > 0) {
                printf("Car(s) leaving Lane %d. Cars before leaving: %d\n", i + 1, lanes[i].cars_count);
                lanes[i].cars_count = 0; // Cars leave the lane
            }
            printf("Traffic light for Lane %d is RED.\n", i + 1);
            pthread_mutex_unlock(&lane_mutex[i]);
        }
    }
    
    return NULL;
}

int main() {
    srand(time(NULL));
    
    // Initialize lanes
    for (int i = 0; i < NUM_LANES; i++) {
        lanes[i].lane_id = i;
        lanes[i].cars_count = 0;
        pthread_mutex_init(&lane_mutex[i], NULL);
    }

    pthread_t car_threads[NUM_LANES];
    
    // Create threads for car arrivals in each lane
    for (int i = 0; i < NUM_LANES; i++) {
        pthread_create(&car_threads[i], NULL, car_arrival, &lanes[i].lane_id);
    }

    // Create traffic light controller thread
    pthread_t traffic_light_thread;
    pthread_create(&traffic_light_thread, NULL, traffic_light_controller, NULL);

    // Wait for car arrival threads to finish
    for (int i = 0; i < NUM_LANES; i++) {
        pthread_join(car_threads[i], NULL);
    }
    
    // Terminate traffic light thread (in a real world scenario, this would need a proper stop condition)
    pthread_cancel(traffic_light_thread);
    
    // Clean up mutexes
    for (int i = 0; i < NUM_LANES; i++) {
        pthread_mutex_destroy(&lane_mutex[i]);
    }

    printf("Traffic simulation ended.\n");
    return 0;
}