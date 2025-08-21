//MISTRAL-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_ROADS 10
#define MAX_CARS 50
#define MIN_SPEED 1
#define MAX_SPEED 10
#define ROAD_LENGTH 100
#define TIME_STEP 1
#define NUM_THREADS MAX_CARS

typedef struct {
    int id;
    int position;
    int speed;
} Car;

Car cars[MAX_CARS];
int roads[MAX_ROADS][ROAD_LENGTH];

pthread_mutex_t cars_mutex;
pthread_cond_t cars_cond;
pthread_cond_t traffic_lights[MAX_ROADS];

void generate_random_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    }
}

void init_roads() {
    for (int i = 0; i < MAX_ROADS; i++) {
        for (int j = 0; j < ROAD_LENGTH; j++) {
            roads[i][j] = -1;
        }
    }
}

void setup_traffic_lights() {
    pthread_cond_init(&cars_cond, NULL);
    pthread_mutex_init(&cars_mutex, NULL);

    for (int i = 0; i < MAX_ROADS; i++) {
        pthread_cond_init(&traffic_lights[i], NULL);
    }
}

void simulate_traffic() {
    generate_random_cars();
    init_roads();
    setup_traffic_lights();

    while (1) {
        for (int i = 0; i < MAX_CARS; i++) {
            int car_id = cars[i].id;
            int car_pos = cars[i].position;
            int car_speed = cars[i].speed;

            pthread_mutex_lock(&cars_mutex);

            // Wait at the traffic light
            while (roads[car_pos][car_pos + 1] != -1) {
                pthread_cond_wait(&traffic_lights[car_pos], &cars_mutex);
            }

            // Move the car
            roads[car_pos][car_pos] = car_id;
            car_pos += car_speed;
            roads[car_pos][car_pos - 1] = -1;

            cars[car_id].position = car_pos;

            pthread_mutex_unlock(&cars_mutex);

            if (car_pos >= ROAD_LENGTH) {
                printf("Car %d reached the end of the road.\n", car_id);
                exit(0);
            }

            // Wait for some time before the next move
            usleep(TIME_STEP * 1000);
        }
    }
}

int main() {
    pthread_t threads[NUM_THREADS];

    simulate_traffic();

    return 0;
}