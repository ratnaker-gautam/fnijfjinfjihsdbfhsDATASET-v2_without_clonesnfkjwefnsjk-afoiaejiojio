//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>
#define MAX_VEHICLES 100
#define MAX_LANES 10
#define MAX_SPEED 60
int vehicles[MAX_VEHICLES];
int lanes[MAX_LANES];
int speeds[MAX_VEHICLES];
int num_vehicles = 0;
int num_lanes = 0;
int num_speeds = 0;
pthread_mutex_t mutex;
pthread_cond_t cond;
void* simulate_traffic(void* arg) {
    int vehicle = *(int*)arg;
    int lane = vehicle % num_lanes;
    int speed = speeds[vehicle];
    int start_time = rand() % 60;
    int end_time = rand() % 60;
    int distance = rand() % 1000;
    printf("Vehicle %d starts at lane %d with speed %d and travels %d meters in %d seconds.\n", vehicle, lane, speed, distance, (end_time - start_time));
    sleep((end_time - start_time) + 1);
    printf("Vehicle %d ends at lane %d with speed %d.\n", vehicle, lane, speed);
    return NULL;
}
int main() {
    srand(time(NULL));
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i] = i;
        speeds[i] = MAX_SPEED;
    }
    for (int i = 0; i < MAX_LANES; i++) {
        lanes[i] = i;
    }
    int num_threads = MAX_VEHICLES;
    pthread_t threads[MAX_VEHICLES];
    int vehicle_ids[MAX_VEHICLES];
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicle_ids[i] = i;
    }
    for (int i = 0; i < MAX_VEHICLES; i++) {
        int thread_id = rand() % num_threads;
        int arg = vehicle_ids[i];
        pthread_create(&threads[thread_id], NULL, simulate_traffic, (void*)&arg);
    }
    for (int i = 0; i < MAX_VEHICLES; i++) {
        pthread_join(threads[i], NULL);
    }
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);
    return 0;
}