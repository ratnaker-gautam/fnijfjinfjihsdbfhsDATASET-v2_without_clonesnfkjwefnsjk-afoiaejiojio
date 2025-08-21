//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define NUM_CARS 5
#define ROAD_LENGTH 50
#define SLEEP_TIME 1

typedef struct {
    int id;
    int position;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t mutex;

void* car_function(void* arg) {
    Car* car = (Car*) arg;

    while (car->position < ROAD_LENGTH) {
        // Simulate movement
        sleep(SLEEP_TIME);

        // Move the car forward
        pthread_mutex_lock(&mutex);
        car->position += 1;

        // Display the current state of the road
        printf("\r");
        for (int i = 0; i < ROAD_LENGTH; i++) {
            if (i == car->position) {
                printf("C");  // C indicates the car's position
            } else {
                printf("=");
            }
        }
        printf(" - Car %d\n", car->id);
        fflush(stdout);
        pthread_mutex_unlock(&mutex);
    }

    printf("Car %d has reached the end of the road!\n", car->id);
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t car_threads[NUM_CARS];
    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        if (pthread_create(&car_threads[i], NULL, car_function, (void*)&cars[i]) != 0) {
            fprintf(stderr, "Error creating thread for car %d\n", i + 1);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}