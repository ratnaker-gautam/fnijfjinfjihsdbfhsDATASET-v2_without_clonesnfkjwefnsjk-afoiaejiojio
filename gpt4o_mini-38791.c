//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define NUM_CARS 10
#define NUM_ROADS 5
#define MAX_SPEED 5

typedef struct {
    int id;
    int speed;
    int position;
    int road_id;
    bool alive;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t road_mutex[NUM_ROADS];

void* drive(void* arg) {
    Car* car = (Car*)arg;

    while (car->alive) {
        // Move car
        pthread_mutex_lock(&road_mutex[car->road_id]);
        
        // Update position
        car->position += car->speed;

        printf("Car %d on Road %d: Position %d\n", car->id, car->road_id, car->position);

        // Check for collision with another car (simple version)
        for (int i = 0; i < NUM_CARS; i++) {
            if (cars[i].alive && cars[i].id != car->id && cars[i].road_id == car->road_id && 
                abs(cars[i].position - car->position) < 2) {
                printf("Collision! Car %d crashed with Car %d on Road %d\n", car->id, cars[i].id, car->road_id);
                car->alive = false;
                cars[i].alive = false;
                break;
            }
        }

        pthread_mutex_unlock(&road_mutex[car->road_id]);

        // Reposition the car based on speed
        sleep(1);
    }

    printf("Car %d has stopped driving.\n", car->id);
    return NULL;
}

void* randomize_speed(void* arg) {
    while (true) {
        sleep(rand() % 5 + 1);
        for (int i = 0; i < NUM_CARS; i++) {
            if (cars[i].alive) {
                int new_speed = rand() % (MAX_SPEED + 1); // speed between 0 and MAX_SPEED
                printf("Car %d changing speed from %d to %d\n", cars[i].id, cars[i].speed, new_speed);
                pthread_mutex_lock(&road_mutex[cars[i].road_id]);
                cars[i].speed = new_speed;
                pthread_mutex_unlock(&road_mutex[cars[i].road_id]);
            }
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t threads[NUM_CARS];
    pthread_t speed_thread;

    // Initialize roads
    for (int i = 0; i < NUM_ROADS; i++) {
        pthread_mutex_init(&road_mutex[i], NULL);
    }

    // Initialize cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].speed = rand() % (MAX_SPEED + 1);
        cars[i].position = 0;
        cars[i].road_id = rand() % NUM_ROADS;
        cars[i].alive = true;
        pthread_create(&threads[i], NULL, drive, (void*)&cars[i]);
    }

    // Create speed randomizer thread
    pthread_create(&speed_thread, NULL, randomize_speed, NULL);

    // Join car threads
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(threads[i], NULL);
    }
    // Terminate speed randomizer thread
    pthread_cancel(speed_thread);

    // Clean up
    for (int i = 0; i < NUM_ROADS; i++) {
        pthread_mutex_destroy(&road_mutex[i]);
    }

    printf("Traffic simulation ended.\n");
    return 0;
}