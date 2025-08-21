//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>

#define NUM_CARS 100
#define NUM_LANES 3
#define ROAD_LENGTH 1000

// Traffic light states
#define RED 0
#define GREEN 1
#define YELLOW 2

// Car states
#define STOPPED 0
#define MOVING 1
#define STOPPING 2

// Global variables
int traffic_lights[NUM_LANES];
int cars[NUM_CARS];
int road[ROAD_LENGTH];

// Thread function for each car
void *car_thread(void *arg) {
    int car_id = (int)arg;

    // Initialize car state
    cars[car_id] = STOPPED;

    // Loop until the car reaches the end of the road
    while (road[car_id] < ROAD_LENGTH) {
        
        //Sleep and increase car stress
        usleep(rand()%500000); 

        // Check if the traffic light is green
        if (traffic_lights[road[car_id] / NUM_LANES] == GREEN) {
            // If the car is stopped, start moving
            if (cars[car_id] == STOPPED) {
                cars[car_id] = MOVING;
            }
            
            // if car is moving, progress
            else if (cars[car_id] == MOVING) {
                road[car_id]++;
                
                // if car reaches the end of the road, stop
                if (road[car_id] >= ROAD_LENGTH) {
                    cars[car_id] = STOPPED;
                }
            }
        } 
        
        // If the traffic light is red
        else if (traffic_lights[road[car_id] / NUM_LANES] == RED) {
            // If the car is moving, start stopping
            if (cars[car_id] == MOVING) {
                cars[car_id] = STOPPING;
            }
            // if stopping, stop
            else if (cars[car_id] == STOPPING){
                cars[car_id] = STOPPED;
            }
        }
    }

    return NULL;
}

// Thread function for each traffic light
void *traffic_light_thread(void *arg) {
    int lane_id = (int)arg;

    // Initialize traffic light state
    traffic_lights[lane_id] = GREEN;

    // Loop forever
    while (1) {
        // Change the traffic light state after a random amount of time
        sleep(rand() % 10);
        traffic_lights[lane_id] = (traffic_lights[lane_id] + 1) % 3;
    }

    return NULL;
}

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));
    
    // Spawning threads for cars and traffic lights
    pthread_t car_threads[NUM_CARS];
    pthread_t traffic_light_threads[NUM_LANES];

    for (int i = 0; i < NUM_CARS; i++) {
        pthread_create(&car_threads[i], NULL, car_thread, (void *)i);
    }
    
    for (int i = 0; i < NUM_LANES; i++) {
        pthread_create(&traffic_light_threads[i], NULL, traffic_light_thread, (void *)i);
    }
    
    // Wait for all threads to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }
    
    for (int i = 0; i < NUM_LANES; i++) {
        pthread_join(traffic_light_threads[i], NULL);
    }

    return 0;
}