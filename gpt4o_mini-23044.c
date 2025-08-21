//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define ROAD_LENGTH 20
#define NUM_CARS 5
#define SLEEP_TIME 100000 // In microseconds

typedef struct {
    int id;
    int position;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t mutex;

void* move_car(void* arg) {
    Car* car = (Car*)arg;

    while (1) {
        pthread_mutex_lock(&mutex);
        
        // Move car forward if possible
        if (car->position < ROAD_LENGTH - 1) {
            car->position++;
        }
        
        // Print the current state of the road
        printf("\033[H\033[J"); // Clear the screen
        for (int i = 0; i < ROAD_LENGTH; i++) {
            int isCarHere = 0;
            for (int j = 0; j < NUM_CARS; j++) {
                if (cars[j].position == i) {
                    printf("C ");
                    isCarHere = 1;
                    break;
                }
            }
            if (!isCarHere) {
                printf(". ");
            }
        }
        printf("\n");

        pthread_mutex_unlock(&mutex);
        usleep(SLEEP_TIME); // Sleep to simulate time for car to move
    }

    return NULL;
}

int main() {
    pthread_t carThreads[NUM_CARS];
    pthread_mutex_init(&mutex, NULL);
    
    srand(time(NULL));
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0; // Start all cars at the beginning
        pthread_create(&carThreads[i], NULL, move_car, (void*)&cars[i]);
    }
    
    // Join the threads (this code will never be reached, but included for safety)
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(carThreads[i], NULL);
    }
    
    pthread_mutex_destroy(&mutex);
    return 0;
}