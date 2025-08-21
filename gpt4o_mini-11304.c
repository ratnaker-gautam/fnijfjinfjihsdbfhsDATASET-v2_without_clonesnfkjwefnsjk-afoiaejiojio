//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_CARS 100
#define ROAD_LENGTH 50

typedef struct {
    int id;
    int position;
    int speed;
    int isMoving;
} Car;

Car cars[MAX_CARS];
pthread_mutex_t lock;

void *car_movement(void *arg) {
    Car *car = (Car *)arg;
    while (car->position < ROAD_LENGTH) {
        pthread_mutex_lock(&lock);
        
        if (car->isMoving) {
            car->position += car->speed;
            if (car->position > ROAD_LENGTH) {
                car->position = ROAD_LENGTH;
            }
            printf("Car %d moved to position %d\n", car->id, car->position);
        }

        pthread_mutex_unlock(&lock);
        usleep(100000); // Sleep for 0.1 seconds
    }
    return NULL;
}

void initialize_cars(int numberOfCars) {
    for (int i = 0; i < numberOfCars; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        cars[i].speed = rand() % 3 + 1; // Speed between 1 and 3
        cars[i].isMoving = 1; // Start moving
    }
}

void print_road() {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = ' ';
    }
    road[ROAD_LENGTH] = '\0';

    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = 'C'; // Mark car's position
        }
    }
    printf("%s\n", road);
}

int main() {
    srand(time(NULL));
    pthread_t threads[MAX_CARS];
    int numberOfCars = 10; // Set number of cars

    pthread_mutex_init(&lock, NULL);
    initialize_cars(numberOfCars);

    // Create threads for each car
    for (int i = 0; i < numberOfCars; i++) {
        pthread_create(&threads[i], NULL, car_movement, (void *)&cars[i]);
    }

    // Simulation loop
    while (1) {
        pthread_mutex_lock(&lock);
        print_road();
        pthread_mutex_unlock(&lock);
        usleep(500000); // Print road every 0.5 seconds

        // Randomly stop/start cars
        for (int i = 0; i < numberOfCars; i++) {
            if (rand() % 2 == 0) {
                cars[i].isMoving = !cars[i].isMoving;
                printf("Car %d is now %s\n", cars[i].id, cars[i].isMoving ? "moving" : "stopped");
            }
        }

        // Break if all cars have reached the end of the road
        int allFinished = 1;
        for (int i = 0; i < numberOfCars; i++) {
            if (cars[i].position < ROAD_LENGTH) {
                allFinished = 0;
                break;
            }
        }
        if (allFinished) {
            break;
        }
    }

    // Clean up threads
    for (int i = 0; i < numberOfCars; i++) {
        pthread_cancel(threads[i]);
        pthread_join(threads[i], NULL);
    }
    
    pthread_mutex_destroy(&lock);
    printf("Traffic simulation completed!\n");
    return 0;
}