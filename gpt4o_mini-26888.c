//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define NUM_VEHICLES 5
#define NUM_LANES 3
#define ROAD_LENGTH 20

typedef struct {
    int id;
    int lane;
    int position;
    int speed;
    char type[10];
} Vehicle;

Vehicle vehicles[NUM_VEHICLES];
pthread_mutex_t mutex;

void* move_vehicle(void* arg) {
    Vehicle* v = (Vehicle*)arg;

    while (v->position < ROAD_LENGTH) {
        pthread_mutex_lock(&mutex);
        v->position += v->speed;
        if (v->position >= ROAD_LENGTH) {
            v->position = ROAD_LENGTH;
        }
        printf("Vehicle %d (%s) in lane %d moved to position %d\n", v->id, v->type, v->lane, v->position);
        pthread_mutex_unlock(&mutex);
        sleep(1);  // Simulate time passing
    }
    return NULL;
}

void initialize_vehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].lane = rand() % NUM_LANES; // Random lane
        vehicles[i].position = 0;
        vehicles[i].speed = 1 + rand() % 3; // Speed between 1 and 3
        strcpy(vehicles[i].type, (i % 2 == 0) ? "Car" : "Truck"); // Alternating types
    }
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_VEHICLES];
    pthread_mutex_init(&mutex, NULL);

    initialize_vehicles();

    // Create threads for each vehicle
    for (int i = 0; i < NUM_VEHICLES; i++) {
        if (pthread_create(&threads[i], NULL, move_vehicle, &vehicles[i]) != 0) {
            fprintf(stderr, "Error creating thread for Vehicle %d\n", vehicles[i].id);
            return 1;
        }
    }

    // Join threads to wait for them to finish
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&mutex);
    printf("All vehicles have reached the end of the road!\n");
    return 0;
}