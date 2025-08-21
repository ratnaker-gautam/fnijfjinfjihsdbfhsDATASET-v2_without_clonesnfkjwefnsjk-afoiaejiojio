//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define NUM_CARS 10
#define ROAD_LENGTH 20
#define MAX_SPEED 2
#define NUM_LANES 1

typedef struct {
    int id;
    int position;
    int speed;
    int lane;
    int is_moving;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *move_car(void *arg) {
    Car *car = (Car *)arg;

    while (car->position < ROAD_LENGTH) {
        pthread_mutex_lock(&mutex);
        if (car->is_moving) {
            car->position += car->speed;
            if (car->position > ROAD_LENGTH) {
                car->position = ROAD_LENGTH;
            }
            printf("Car %d is at position %d in lane %d\n", car->id, car->position, car->lane);
        }
        pthread_mutex_unlock(&mutex);
        usleep(100000); // Sleep for 100ms
    }
    return NULL;
}

void *control_traffic(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        for (int i = 0; i < NUM_CARS; i++) {
            if (cars[i].position < ROAD_LENGTH) {
                if (rand() % 5 == 0) {
                    cars[i].speed = rand() % (MAX_SPEED + 1);
                }  
                cars[i].is_moving = 1;
            }
        }
        pthread_mutex_unlock(&mutex);
        usleep(500000); // sleep for 500ms
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t car_threads[NUM_CARS], traffic_control_thread;
    
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0;
        cars[i].speed = 0;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].is_moving = 0;
        
        pthread_create(&car_threads[i], NULL, move_car, &cars[i]);
    }

    pthread_create(&traffic_control_thread, NULL, control_traffic, NULL);

    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }
    
    pthread_cancel(traffic_control_thread);
    pthread_mutex_destroy(&mutex);
    
    printf("Traffic simulation finished.\n");
    return 0;
}