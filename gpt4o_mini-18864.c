//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define CARS 10
#define ROAD_LENGTH 40
#define SLEEP_TIME 1

typedef struct {
    int id;
    int position;
    bool isMoving;
} Car;

Car cars[CARS];
pthread_mutex_t road_lock;

void *simulate_car(void *arg) {
    Car *car = (Car *)arg;
    
    while (true) {
        pthread_mutex_lock(&road_lock);

        if (car->isMoving && car->position < ROAD_LENGTH - 1) {
            car->position++;
            printf("Car %d moved to position %d\n", car->id, car->position);
        } else if (!car->isMoving && car->position > 0) {
            car->position--;
            printf("Car %d reversed to position %d\n", car->id, car->position);
        }

        // Simulating random decision making of the cars
        car->isMoving = (rand() % 2 == 0);
        
        pthread_mutex_unlock(&road_lock);
        sleep(SLEEP_TIME);
    }
    
    return NULL;
}

void start_traffic_simulation() {
    pthread_t threads[CARS];
    pthread_mutex_init(&road_lock, NULL);
    
    for (int i = 0; i < CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0; // Starting at the beginning of the road
        cars[i].isMoving = true; // Cars initially moving
        pthread_create(&threads[i], NULL, simulate_car, (void *)&cars[i]);
    }

    for (int i = 0; i < CARS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&road_lock);
}

int main() {
    srand(time(NULL));
    printf("Sherlock Holmes Traffic Flow Simulation\n");
    printf("========================================\n");
    start_traffic_simulation();
    
    return 0;
}