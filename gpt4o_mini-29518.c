//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: scalable
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define NUM_VEHICLES 10
#define INTERSECTION_LIMIT 3

pthread_mutex_t mutex;
int vehicles_in_intersection = 0;

void* vehicle(void* direction) {
    char* dir = (char*)direction;

    printf("%s vehicle approaching intersection...\n", dir);
    sleep(rand() % 3);  // Simulating time taken to reach the intersection

    pthread_mutex_lock(&mutex);
    
    while (vehicles_in_intersection >= INTERSECTION_LIMIT) {
        printf("%s vehicle waiting at intersection...\n", dir);
        pthread_mutex_unlock(&mutex);
        sleep(1);  // Wait before checking again
        pthread_mutex_lock(&mutex);
    }

    vehicles_in_intersection++;
    printf("%s vehicle entering intersection. Vehicles in intersection: %d\n", dir, vehicles_in_intersection);
    pthread_mutex_unlock(&mutex);

    sleep(rand() % 5 + 1);  // Simulating time taken to cross the intersection

    pthread_mutex_lock(&mutex);
    vehicles_in_intersection--;
    printf("%s vehicle leaving intersection. Vehicles in intersection: %d\n", dir, vehicles_in_intersection);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t vehicles[NUM_VEHICLES];
    char* directions[4] = {"North", "South", "East", "West"};

    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < NUM_VEHICLES; i++) {
        char* direction = directions[rand() % 4];
        pthread_create(&vehicles[i], NULL, vehicle, direction);
        sleep(1);  // Stagger vehicle arrivals
    }

    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_join(vehicles[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    printf("Traffic simulation complete.\n");

    return 0;
}