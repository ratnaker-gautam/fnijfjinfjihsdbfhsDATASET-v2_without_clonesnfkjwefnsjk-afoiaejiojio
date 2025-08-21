//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_CARS 10
#define MAX_ROAD_LENGTH 50

typedef struct {
    int id;
    int position;
    int speed;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t road_lock;

void* drive(void* arg) {
    Car* car = (Car*)arg;
    
    while (1) {
        // Randomize speed
        car->speed = rand() % 6 + 1; // Speed between 1 and 5
        pthread_mutex_lock(&road_lock);
        
        // Move car forward
        car->position += car->speed;
        if (car->position >= MAX_ROAD_LENGTH) {
            car->position = 0; // Loop back to the start
        }
        
        // Print the road
        printf("Road: ");
        for (int i = 0; i < MAX_ROAD_LENGTH; i++) {
            if (i == car->position) {
                printf("C%d ", car->id); // Representing Car by its ID
            } else {
                printf(". "); // Empty space
            }
        }
        printf("\n");
        
        pthread_mutex_unlock(&road_lock);
        usleep(500000); // sleep for half a second
    }
    
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_mutex_init(&road_lock, NULL);
    
    pthread_t car_threads[NUM_CARS];
    
    // Initialize cars and create threads
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        cars[i].speed = 0;
        pthread_create(&car_threads[i], NULL, drive, (void*)&cars[i]);
    }
    
    // Wait for threads to finish (they won't in this infinite loop)
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }
    
    pthread_mutex_destroy(&road_lock);
    return 0;
}