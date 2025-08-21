//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_THREADS 10
#define MAX_LOCATIONS 100

struct location {
    double latitude;
    double longitude;
    char name[50];
};

struct thread_data {
    int thread_id;
    struct location *locations;
    int num_locations;
};

void *thread_func(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int i;

    for (i = 0; i < data->num_locations; i++) {
        printf("Thread %d: Location %s (%f, %f)\n", data->thread_id, data->locations[i].name, data->locations[i].latitude, data->locations[i].longitude);
        sleep(1);
    }

    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[MAX_THREADS];
    struct location locations[MAX_LOCATIONS];
    struct thread_data thread_data[MAX_THREADS];

    // Initialize random seed
    srand(time(NULL));

    // Populate locations array with random coordinates and names
    for (i = 0; i < MAX_LOCATIONS; i++) {
        locations[i].latitude = rand() % 90 + 1;
        locations[i].longitude = rand() % 180 + 1;
        sprintf(locations[i].name, "Location %d", i + 1);
    }

    // Create threads and pass location data to each thread
    for (i = 0; i < MAX_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].locations = locations;
        thread_data[i].num_locations = MAX_LOCATIONS / MAX_THREADS;

        pthread_create(&threads[i], NULL, thread_func, (void *)&thread_data[i]);
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}