//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANES 3
#define MAX_TRAFFIC 5
#define WAIT_TIME 1

typedef struct {
    int id;
    int lane;
    bool in_queue;
} Car;

typedef struct {
    Car cars[MAX_CARS];
    int car_count;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} Traffic;

Traffic traffic;

void initialize_traffic() {
    traffic.car_count = 0;
    pthread_mutex_init(&traffic.mutex, NULL);
    pthread_cond_init(&traffic.cond, NULL);
}

void *car_thread(void *arg) {
    Car *car = (Car *)arg;

    while (true) {
        pthread_mutex_lock(&traffic.mutex);
        
        if (traffic.car_count < MAX_CARS) {
            car->in_queue = true;
            traffic.cars[traffic.car_count++] = *car;
            printf("Car %d entered lane %d\n", car->id, car->lane);
            car->in_queue = false;
            pthread_cond_broadcast(&traffic.cond);
        } else {
            printf("Car %d is waiting to enter lane %d\n", car->id, car->lane);
            pthread_cond_wait(&traffic.cond, &traffic.mutex);
            printf("Car %d has resumed and is now in the lane %d\n", car->id, car->lane);
        }
        
        pthread_mutex_unlock(&traffic.mutex);
        sleep(WAIT_TIME);  // Simulating time spent in lane
    }

    return NULL;
}

void *traffic_controller(void *arg) {
    while (true) {
        pthread_mutex_lock(&traffic.mutex);
        
        if (traffic.car_count > 0) {
            printf("Traffic Controller is managing %d cars in the lanes.\n", traffic.car_count);
            // Randomly remove a car from the traffic flow
            int car_to_depart = rand() % traffic.car_count;
            printf("Car %d has left the lane.\n", traffic.cars[car_to_depart].id);
            for (int i = car_to_depart; i < traffic.car_count - 1; i++) {
                traffic.cars[i] = traffic.cars[i + 1];
            }
            traffic.car_count--;
            pthread_cond_broadcast(&traffic.cond);
        }
        
        pthread_mutex_unlock(&traffic.mutex);
        sleep(WAIT_TIME);  // Control time
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    initialize_traffic();

    pthread_t traffic_ctrl_thread;
    pthread_create(&traffic_ctrl_thread, NULL, traffic_controller, NULL);

    pthread_t car_threads[MAX_CARS];
    Car cars[MAX_CARS];
    
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i + 1; 
        cars[i].lane = i % MAX_LANES; 
        cars[i].in_queue = false;
        pthread_create(&car_threads[i], NULL, car_thread, (void *)&cars[i]);
        sleep(1);  // Slight delay to simulate cars arriving over time
    }

    for (int i = 0; i < MAX_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }

    pthread_join(traffic_ctrl_thread, NULL);
    pthread_mutex_destroy(&traffic.mutex);
    pthread_cond_destroy(&traffic.cond);
    
    return 0;
}