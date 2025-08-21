//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_CITIES 10
#define DAYS_IN_YEAR 365

struct City {
    char name[20];
    int temperature;
    int humidity;
};

struct City cities[NUM_CITIES];

void init_cities() {
    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].temperature = rand() % 100;
        cities[i].humidity = rand() % 100;
    }
}

void print_city(int city_id) {
    printf("City: %s\n", cities[city_id].name);
    printf("Temperature: %d\n", cities[city_id].temperature);
    printf("Humidity: %d\n", cities[city_id].humidity);
}

void simulate_weather(int city_id, int days) {
    for (int i = 0; i < days; i++) {
        int temp_change = rand() % 10 - 5;
        int humidity_change = rand() % 10 - 5;
        cities[city_id].temperature += temp_change;
        cities[city_id].humidity += humidity_change;
        if (cities[city_id].temperature < 0) {
            cities[city_id].temperature = 0;
        }
        if (cities[city_id].humidity < 0) {
            cities[city_id].humidity = 0;
        }
        if (cities[city_id].temperature > 100) {
            cities[city_id].temperature = 100;
        }
        if (cities[city_id].humidity > 100) {
            cities[city_id].humidity = 100;
        }
    }
}

void *thread_simulate_weather(void *arg) {
    int city_id = *(int *) arg;
    int days_to_simulate = DAYS_IN_YEAR / NUM_CITIES;
    simulate_weather(city_id, days_to_simulate);
}

int main() {
    srand(time(NULL));
    init_cities();
    pthread_t threads[NUM_CITIES];
    for (int i = 0; i < NUM_CITIES; i++) {
        pthread_create(&threads[i], NULL, thread_simulate_weather, &i);
    }
    for (int i = 0; i < NUM_CITIES; i++) {
        pthread_join(threads[i], NULL);
    }
    for (int i = 0; i < NUM_CITIES; i++) {
        print_city(i);
    }
    return 0;
}