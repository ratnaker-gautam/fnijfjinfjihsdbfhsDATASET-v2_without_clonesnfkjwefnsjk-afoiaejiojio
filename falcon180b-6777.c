//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define WEATHER_TYPES 5

typedef struct {
    int id;
    int weather_type;
} thread_data_t;

void *simulate_weather(void *param) {
    thread_data_t *data = (thread_data_t *) param;
    int id = data->id;
    int weather_type = data->weather_type;

    printf("Thread %d is simulating weather type %d\n", id, weather_type);

    for (int i = 0; i < 10; i++) {
        printf("Thread %d: Weather update %d - %d\n", id, i + 1, weather_type);
        fflush(stdout);
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].weather_type = rand() % WEATHER_TYPES;

        printf("Creating thread %d with weather type %d\n", i + 1, data[i].weather_type);

        pthread_create(&threads[i], NULL, simulate_weather, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}