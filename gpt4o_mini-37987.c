//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_CARS 10
#define ROAD_LENGTH 100
#define MAX_SPEED 5

typedef struct {
    int id;
    int position;
    int speed;
    pthread_t thread;
} Car;

sem_t road_lock;

void* move_car(void* arg) {
    Car* car = (Car*)arg;

    while (car->position < ROAD_LENGTH) {
        sem_wait(&road_lock);

        car->position += car->speed;

        if (car->position >= ROAD_LENGTH) {
            car->position = ROAD_LENGTH; // Final position
        }
        
        printf("Car %d at position %d with speed %d\n", car->id, car->position, car->speed);

        sem_post(&road_lock);
        usleep((1 + rand() % MAX_SPEED) * 100000); // Sleep for some time based on speed
    }

    printf("Car %d has reached the end of the road.\n", car->id);
    return NULL;
}

void initialize_cars(Car* cars, int num_cars) {
    srand(time(NULL));
    for (int i = 0; i < num_cars; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        cars[i].speed = 1 + rand() % MAX_SPEED; // Random speed between 1 and MAX_SPEED
        pthread_create(&cars[i].thread, NULL, move_car, (void*)&cars[i]);
    }
}

int main() {
    Car cars[NUM_CARS];
    
    sem_init(&road_lock, 0, 1); // Initialize semaphore for road access

    initialize_cars(cars, NUM_CARS);

    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(cars[i].thread, NULL); // Wait for all cars to finish
    }

    sem_destroy(&road_lock); // Clean up semaphore
    
    printf("All cars have reached the destination!\n");
    return 0;
}