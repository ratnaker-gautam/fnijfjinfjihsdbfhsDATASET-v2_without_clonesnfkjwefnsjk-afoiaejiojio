//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define ROAD_LENGTH 10
#define NUMBER_OF_CARS 5

sem_t traffic_light;   // Semaphore for traffic light control
int road[ROAD_LENGTH]; // Simulation road
pthread_mutex_t road_mutex; // Mutex for road access

typedef struct {
    int id;           // Car ID
    int position;     // Car position on the road
    int direction;    // 1 for right, -1 for left
} Car;

void* car_function(void* arg) {
    Car* car = (Car*)arg;
    int sleep_time;

    while(1) {
        pthread_mutex_lock(&road_mutex);

        if (car->position < ROAD_LENGTH - 1 && car->direction == 1) { // Moving right
            road[car->position] = 0; // Leave current position
            car->position += 1;      // Move to the next position
            road[car->position] = car->id; // Occupy new position

        } else if (car->position > 0 && car->direction == -1) { // Moving left
            road[car->position] = 0; // Leave current position
            car->position -= 1;      // Move to the previous position
            road[car->position] = car->id; // Occupy new position
        }

        // Print the current state of the road
        printf("Road: ");
        for (int i = 0; i < ROAD_LENGTH; i++) {
            if (road[i] == 0)
                printf(". ");
            else
                printf("%d ", road[i]);
        }
        printf("\n");

        pthread_mutex_unlock(&road_mutex);
        
        // Simulate time for car movement
        sleep_time = rand() % 3 + 1; // Random sleep time between 1 to 3 seconds
        sleep(sleep_time);
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    
    // Initialize the road
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = 0; // 0 means the position is empty
    }

    // Initialize mutex and semaphore
    pthread_mutex_init(&road_mutex, NULL);
    sem_init(&traffic_light, 0, 1);

    pthread_t car_threads[NUMBER_OF_CARS];
    Car cars[NUMBER_OF_CARS];

    // Create cars
    for (int i = 0; i < NUMBER_OF_CARS; i++) {
        cars[i].id = i + 1; // Initialize car ID
        cars[i].position = 0; // Start position
        cars[i].direction = (rand() % 2) == 0 ? 1 : -1; // Random direction
        road[cars[i].position] = cars[i].id; // Place car on the road

        if (pthread_create(&car_threads[i], NULL, car_function, (void*)&cars[i]) != 0) {
            printf("Error creating thread for car %d\n", cars[i].id);
            return 1;
        }
    }

    // Main thread waits for car threads to finish
    for (int i = 0; i < NUMBER_OF_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&road_mutex);
    sem_destroy(&traffic_light);
    
    return 0;
}