//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10
#define NUM_CITIES 10

typedef struct {
    int id;
    char name[20];
    int temperature;
    int humidity;
    int wind_speed;
} City;

City cities[NUM_CITIES];

void *update_weather(void *arg) {
    int id = *(int *) arg;
    City *city = &cities[id];

    srand(time(NULL) + id);

    while (1) {
        city->temperature = rand() % 30 + 1;
        city->humidity = rand() % 100;
        city->wind_speed = rand() % 11 + 1;

        printf("City %s: Temperature %d°C, Humidity %d%% and Wind Speed %d km/h\n",
               city->name, city->temperature, city->humidity, city->wind_speed);

        sleep(5);
    }

    return NULL;
}

int main() {
    int i;

    for (i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        cities[i].id = i;
    }

    pthread_t threads[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, update_weather, (void *) &i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}