//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_CITIES 10

struct city {
    char name[20];
    int temperature;
    int humidity;
};

struct city cities[MAX_CITIES];

void update_weather(void *city_ptr) {
    struct city *city = (struct city *) city_ptr;

    int new_temperature = city->temperature + (rand() % 10 - 5);
    int new_humidity = city->humidity + (rand() % 10 - 5);

    if (new_temperature < 0) {
        new_temperature = 0;
    } else if (new_temperature > 50) {
        new_temperature = 50;
    }

    if (new_humidity < 0) {
        new_humidity = 0;
    } else if (new_humidity > 100) {
        new_humidity = 100;
    }

    city->temperature = new_temperature;
    city->humidity = new_humidity;
}

int main() {
    srand(time(NULL));

    int i;
    for (i = 0; i < MAX_CITIES; i++) {
        cities[i].temperature = rand() % 50 + 1;
        cities[i].humidity = rand() % 100 + 1;
    }

    pthread_t threads[NUM_THREADS];

    int thread_id;
    for (thread_id = 0; thread_id < NUM_THREADS; thread_id++) {
        pthread_create(&threads[thread_id], NULL, update_weather, &cities[thread_id]);
    }

    for (thread_id = 0; thread_id < NUM_THREADS; thread_id++) {
        pthread_join(threads[thread_id], NULL);
    }

    printf("Current weather conditions:\n");
    for (i = 0; i < MAX_CITIES; i++) {
        printf("City: %s\n", cities[i].name);
        printf("Temperature: %d°C\n", cities[i].temperature);
        printf("Humidity: %d%%\n\n", cities[i].humidity);
    }

    return 0;
}