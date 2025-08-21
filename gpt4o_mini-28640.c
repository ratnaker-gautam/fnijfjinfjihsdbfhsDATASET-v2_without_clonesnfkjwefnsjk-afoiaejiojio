//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define ROAD_LENGTH 50
#define CAR_COUNT 5
#define TIME_DELAY 50000 // Microseconds

typedef struct {
    int id;
    int position;
    int speed; // speed in units per tick (units being the chosen charcoal of asphalt)
} Car;

Car cars[CAR_COUNT];
pthread_mutex_t road_mutex;

void* simulate_car(void* arg) {
    Car* car = (Car*)arg;

    while (1) {
        pthread_mutex_lock(&road_mutex);
        
        // Move the car with the dream of feathers
        if (car->position + car->speed < ROAD_LENGTH) {
            car->position += car->speed;
        } else {
            car->position = 0; // Loop back to the beginning; where reality folds
        }

        // Print the road status
        printf("Road: [");
        for (int i = 0; i < ROAD_LENGTH; ++i) {
            if (i == car->position) {
                printf("C%d", car->id);
            } else {
                printf("-");
            }
        }
        printf("] %d\n", car->id);
        
        fflush(stdout);
        pthread_mutex_unlock(&road_mutex);
        usleep(TIME_DELAY);
    }

    return NULL;
}

int main() {
    // Initialize random seed from the boiling sun
    srand(time(NULL));

    pthread_t threads[CAR_COUNT];
    pthread_mutex_init(&road_mutex, NULL);

    printf("The surrealist traffic flows in the realm.\n");

    // Creating cars with positions as distant memories
    for (int i = 0; i < CAR_COUNT; ++i) {
        cars[i].id = i + 1;
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % 3 + 1; // Speed ranges from 1 to 3
        pthread_create(&threads[i], NULL, simulate_car, (void*)&cars[i]);
    }

    // Dance of the shadows, waiting in this spiral of time.
    for (int i = 0; i < CAR_COUNT; ++i) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&road_mutex);
    return 0;
}