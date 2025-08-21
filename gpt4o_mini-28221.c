//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUMBER_OF_CARS 10
#define GREEN_LIGHT_DURATION 5
#define RED_LIGHT_DURATION 5

pthread_mutex_t mutex;
int cars_in_intersection = 0;

void *car(void *car_id) {
    int id = *(int *)car_id;
    printf("Car %d is approaching the intersection.\n", id);

    // Wait for green light
    pthread_mutex_lock(&mutex);
    while (cars_in_intersection > 0) {
        pthread_mutex_unlock(&mutex);
        printf("Car %d is waiting for the intersection to clear...\n", id);
        sleep(1); // Simulate waiting time
        pthread_mutex_lock(&mutex);
    }
    cars_in_intersection++;
    pthread_mutex_unlock(&mutex);

    printf("Car %d is entering the intersection safely.\n", id);
    sleep(1); // Simulate time taken to cross the intersection

    // Leaving the intersection
    pthread_mutex_lock(&mutex);
    cars_in_intersection--;
    pthread_mutex_unlock(&mutex);
    printf("Car %d has exited the intersection safely.\n", id);

    return NULL;
}

void *traffic_light(void *arg) {
    while (1) {
        printf("Traffic light is GREEN. Cars can pass through.\n");
        sleep(GREEN_LIGHT_DURATION);

        printf("Traffic light is RED. Cars must stop.\n");
        sleep(RED_LIGHT_DURATION);
    }
    return NULL;
}

int main() {
    pthread_t cars[NUMBER_OF_CARS];
    pthread_t light;
    int car_ids[NUMBER_OF_CARS];

    pthread_mutex_init(&mutex, NULL);
    
    printf("Starting traffic light simulation...\n");

    // Create the traffic light thread
    pthread_create(&light, NULL, traffic_light, NULL);

    // Create car threads
    for (int i = 0; i < NUMBER_OF_CARS; i++) {
        car_ids[i] = i + 1; // Assigning car IDs
        pthread_create(&cars[i], NULL, car, (void *)&car_ids[i]);
        sleep(1); // Stagger the arrival of cars
    }

    // Wait for all cars to finish
    for (int i = 0; i < NUMBER_OF_CARS; i++) {
        pthread_join(cars[i], NULL);
    }

    // Optionally, terminate light thread (not achievable in this simple endless loop)
    pthread_cancel(light);
    pthread_join(light, NULL);

    pthread_mutex_destroy(&mutex);
    printf("Traffic light simulation finished.\n");

    return 0;
}