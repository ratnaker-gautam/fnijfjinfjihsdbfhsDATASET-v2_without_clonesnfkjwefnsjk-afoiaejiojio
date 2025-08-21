//Falcon2-11B DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 10

#define TEMPERATURE 0
#define HUMIDITY 1
#define PRESSURE 2

typedef struct {
    int temperature;
    int humidity;
    int pressure;
} WeatherData;

void* simulate_weather(void* arg) {
    WeatherData* data = (WeatherData*)arg;

    for (int i = 0; i < 100; i++) {
        data->temperature = rand() % 100;
        data->humidity = rand() % 100;
        data->pressure = rand() % 100;

        printf("Temperature: %d\n", data->temperature);
        printf("Humidity: %d\n", data->humidity);
        printf("Pressure: %d\n\n", data->pressure);

        sleep(1);
    }

    pthread_exit(NULL);
}

int main() {
    WeatherData data[NUM_THREADS];

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].temperature = rand() % 100;
        data[i].humidity = rand() % 100;
        data[i].pressure = rand() % 100;

        pthread_create(&threads[i], NULL, simulate_weather, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}