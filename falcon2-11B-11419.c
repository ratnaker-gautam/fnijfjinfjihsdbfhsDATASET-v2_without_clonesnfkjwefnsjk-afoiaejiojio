//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_VEHICLES 100
#define MAX_SPEED 60
#define ROAD_LENGTH 5000
#define NUM_LANES 4

typedef struct vehicle {
    int lane;
    int speed;
    int start_time;
    int end_time;
} vehicle_t;

vehicle_t vehicles[NUM_VEHICLES];
int num_vehicles = 0;
int total_vehicles = 0;

void* vehicle_thread(void* arg) {
    vehicle_t* vehicle = (vehicle_t*) arg;
    int lane = vehicle->lane;
    int speed = vehicle->speed;
    int start_time = vehicle->start_time;
    int end_time = vehicle->end_time;

    printf("Vehicle %d is starting at lane %d, speed %d\n", num_vehicles, lane, speed);

    while (num_vehicles < total_vehicles) {
        sleep(1);

        printf("Vehicle %d is moving at lane %d, speed %d\n", num_vehicles, lane, speed);

        if (num_vehicles < total_vehicles) {
            start_time = time(NULL);

            while (num_vehicles < total_vehicles) {
                sleep(1);

                if (start_time + 2 < time(NULL)) {
                    printf("Vehicle %d is finishing at lane %d, speed %d\n", num_vehicles, lane, speed);
                    break;
                }
            }

            end_time = time(NULL);
            printf("Vehicle %d finished at lane %d, speed %d\n", num_vehicles, lane, speed);
        }

        num_vehicles++;
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].lane = rand() % NUM_LANES;
        vehicles[i].speed = rand() % MAX_SPEED;
        vehicles[i].start_time = rand() % 1000;
        vehicles[i].end_time = vehicles[i].start_time + rand() % 5000;
    }

    pthread_t threads[NUM_VEHICLES];
    int thread_ids[NUM_VEHICLES];
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicle_t* vehicle = &vehicles[i];
        thread_ids[i] = pthread_create(&threads[i], NULL, vehicle_thread, vehicle);
    }

    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}