//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_ROADS 4
#define NUM_CARS 20
#define ROAD_LENGTH 10
#define CAR_LENGTH 2
#define RED_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7

int roads[NUM_ROADS];
int cars[NUM_ROADS][ROAD_LENGTH];
int light = 0;

void *car_thread(void *param) {
    int road = *(int *)param;
    int position = 0;
    while (1) {
        if (light == 0) {
            for (int i = 0; i < ROAD_LENGTH; i++) {
                if (cars[road][i] == 0) {
                    position = i;
                    break;
                }
            }
            if (position!= 0) {
                for (int i = position; i < ROAD_LENGTH - CAR_LENGTH; i++) {
                    cars[road][i] = 1;
                }
                position += CAR_LENGTH;
            }
        }
        usleep(100000);
    }
}

void *light_thread(void *param) {
    while (1) {
        light = 0;
        usleep(RED_LIGHT_DURATION * 100000);
        light = 1;
        usleep(GREEN_LIGHT_DURATION * 100000);
    }
}

int main() {
    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i] = i;
        for (int j = 0; j < ROAD_LENGTH; j++) {
            cars[i][j] = 0;
        }
    }
    int threads[NUM_ROADS + 1];
    for (int i = 0; i < NUM_ROADS; i++) {
        threads[i] = (int)malloc(sizeof(int));
        *(int *)threads[i] = i;
        pthread_create(&threads[i + 1], NULL, car_thread, threads[i]);
    }
    threads[NUM_ROADS] = (int)malloc(sizeof(int));
    *(int *)threads[NUM_ROADS] = NUM_ROADS - 1;
    pthread_create(&threads[NUM_ROADS + 1], NULL, light_thread, threads[NUM_ROADS]);
    for (int i = 0; i <= NUM_ROADS; i++) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}