//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define WEATHER_TYPES 4

typedef struct {
    int id;
    char name[20];
    int temperature;
    int humidity;
    int wind_speed;
} Weather;

Weather weather_data[NUM_THREADS];

void *generate_weather(void *arg) {
    int i;
    int weather_type = *(int*)arg;
    for (i = 0; i < 10; i++) {
        weather_data[i % NUM_THREADS].temperature = rand() % 100;
        weather_data[i % NUM_THREADS].humidity = rand() % 100;
        weather_data[i % NUM_THREADS].wind_speed = rand() % 100;
    }
    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    int weather_types[WEATHER_TYPES] = {1, 2, 3, 4};

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        weather_data[i].id = i + 1;
        sprintf(weather_data[i].name, "Thread %d", i + 1);
        pthread_create(&threads[i], NULL, generate_weather, (void*)&weather_types[i % WEATHER_TYPES]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d generated the following weather data:\n", weather_data[i].id);
        printf("Temperature: %d\n", weather_data[i].temperature);
        printf("Humidity: %d\n", weather_data[i].humidity);
        printf("Wind Speed: %d\n\n", weather_data[i].wind_speed);
    }

    return 0;
}