//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define NUM_CITIES 5

struct city {
    char name[20];
    int temperature;
    int humidity;
    int wind_speed;
};

struct thread_data {
    int thread_id;
    struct city *cities;
};

void *update_weather(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int thread_id = data->thread_id;
    struct city *cities = data->cities;

    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].temperature += thread_id;
        cities[i].humidity += thread_id;
        cities[i].wind_speed += thread_id;
    }

    printf("Thread %d updated weather data.\n", thread_id);
    pthread_exit(0);
}

int main() {
    srand(time(0));

    struct city cities[NUM_CITIES];
    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].temperature = rand() % 100;
        cities[i].humidity = rand() % 100;
        cities[i].wind_speed = rand() % 100;
    }

    pthread_t threads[NUM_THREADS];
    struct thread_data thread_data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].cities = cities;
        pthread_create(&threads[i], NULL, update_weather, (void *)&thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Simulation complete.\n");
    return 0;
}