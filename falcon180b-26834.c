//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <pthread.h>

#define NUM_THREADS 10
#define MAX_ALIENS 1000
#define EARTH_RADIUS 6371
#define EARTH_CIRCUMFERENCE 40075

typedef struct {
    int id;
    double latitude;
    double longitude;
} City;

City cities[NUM_THREADS];

void *alien_invasion(void *arg) {
    int thread_id = (int) arg;
    srand(time(NULL) + thread_id);

    for (int i = 0; i < MAX_ALIENS; i++) {
        double latitude = rand() % 90 - 45;
        double longitude = rand() % 180;

        double distance = sqrt(pow(latitude - cities[thread_id].latitude, 2) + pow(longitude - cities[thread_id].longitude, 2));

        if (distance <= EARTH_RADIUS) {
            printf("Alien invasion detected in city %d!\n", thread_id + 1);
            return NULL;
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        cities[i].id = i + 1;
        cities[i].latitude = rand() % 90 - 45;
        cities[i].longitude = rand() % 180;
    }

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, alien_invasion, (void *)i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}