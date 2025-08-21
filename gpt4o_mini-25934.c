//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 20
#define NUM_CARS 5
#define GREEN_LIGHT_DURATION 5
#define RED_LIGHT_DURATION 3

typedef struct {
    int id;
    int position;
    int direction; // 0 for north, 1 for east
} Car;

pthread_mutex_t lock;
int traffic_light; // 0: red, 1: green

void* drive(void* arg) {
    Car* car = (Car*)arg;
    while (1) {
        if (traffic_light == 1) { // Green light
            pthread_mutex_lock(&lock);
            if (car->position < ROAD_LENGTH) {
                car->position++;
                printf("Car %d moving... Position: %d\n", car->id, car->position);
            } else {
                printf("Car %d reached the end of the road!\n", car->id);
                pthread_mutex_unlock(&lock);
                break;
            }
            pthread_mutex_unlock(&lock);
        } else {
            printf("Car %d waiting at the red light...\n", car->id);
        }
        sleep(1);
    }
    return NULL;
}

void* control_traffic_light() {
    while (1) {
        pthread_mutex_lock(&lock);
        traffic_light = 1; // Green light
        printf("Traffic light is GREEN!\n");
        pthread_mutex_unlock(&lock);
        sleep(GREEN_LIGHT_DURATION);

        pthread_mutex_lock(&lock);
        traffic_light = 0; // Red light
        printf("Traffic light is RED!\n");
        pthread_mutex_unlock(&lock);
        sleep(RED_LIGHT_DURATION);
    }
    return NULL;
}

int main() {
    pthread_t cars[NUM_CARS];
    pthread_t traffic_light_controller;

    pthread_mutex_init(&lock, NULL);
    traffic_light = 0; // Start with red light

    // Create traffic light controller thread
    pthread_create(&traffic_light_controller, NULL, control_traffic_light, NULL);

    // Create car threads
    Car cars_arr[NUM_CARS];
    for (int i = 0; i < NUM_CARS; i++) {
        cars_arr[i].id = i + 1;
        cars_arr[i].position = 0;
        cars_arr[i].direction = (i % 2); // Alternate directions
        pthread_create(&cars[i], NULL, drive, (void*)&cars_arr[i]);
    }

    // Join car threads
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(cars[i], NULL);
    }

    // Cleanup
    pthread_cancel(traffic_light_controller);
    pthread_mutex_destroy(&lock);

    return 0;
}