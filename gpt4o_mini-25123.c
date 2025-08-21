//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_VEHICLES 5
#define GREEN_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 2
#define RED_LIGHT_DURATION 5

typedef enum { RED, GREEN, YELLOW } TrafficLightState;

pthread_mutex_t lock;
TrafficLightState currentLight = RED;

void* traffic_light(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        currentLight = GREEN;
        printf("Traffic Light: GREEN\n");
        pthread_mutex_unlock(&lock);
        sleep(GREEN_LIGHT_DURATION);

        pthread_mutex_lock(&lock);
        currentLight = YELLOW;
        printf("Traffic Light: YELLOW\n");
        pthread_mutex_unlock(&lock);
        sleep(YELLOW_LIGHT_DURATION);

        pthread_mutex_lock(&lock);
        currentLight = RED;
        printf("Traffic Light: RED\n");
        pthread_mutex_unlock(&lock);
        sleep(RED_LIGHT_DURATION);
    }
    return NULL;
}

void* vehicle(void* arg) {
    int vehicle_id = *((int*)arg);
    
    while (1) {
        sleep(rand() % 5 + 1); // Vehicles arrive at random intervals

        pthread_mutex_lock(&lock);
        if (currentLight == GREEN || currentLight == YELLOW) {
            printf("Vehicle %d is passing through the intersection (Light: %s)\n",
                   vehicle_id, currentLight == GREEN ? "GREEN" : "YELLOW");
        } else {
            printf("Vehicle %d is waiting at the intersection (Light: RED)\n", vehicle_id);
        }
        pthread_mutex_unlock(&lock);
        
        sleep(1); // Vehicle takes time to get through or wait
    }
    return NULL;
}

int main() {
    pthread_t light_thread;
    pthread_t vehicle_threads[NUM_VEHICLES];
    int vehicle_ids[NUM_VEHICLES];

    srand(time(NULL));
    pthread_mutex_init(&lock, NULL);

    // Create traffic light thread
    pthread_create(&light_thread, NULL, traffic_light, NULL);

    // Create vehicle threads
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicle_ids[i] = i + 1; // Assign vehicle ids starting from 1
        pthread_create(&vehicle_threads[i], NULL, vehicle, &vehicle_ids[i]);
    }

    // Join all the threads
    pthread_join(light_thread, NULL);
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_join(vehicle_threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}