//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define NUM_WEATHER_TYPES 5
#define WEATHER_TYPE_SUNNY 0
#define WEATHER_TYPE_RAINY 1
#define WEATHER_TYPE_CLOUDY 2
#define WEATHER_TYPE_STORMY 3
#define WEATHER_TYPE_SNOWY 4

#define WEATHER_CHANGE_INTERVAL 1000 // in milliseconds

// Function to generate a random number between min and max (inclusive)
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print the current weather in a city
void print_weather(int city, int weather_type) {
    switch(weather_type) {
        case WEATHER_TYPE_SUNNY:
            printf("City %d is sunny.\n", city);
            break;
        case WEATHER_TYPE_RAINY:
            printf("City %d is rainy.\n", city);
            break;
        case WEATHER_TYPE_CLOUDY:
            printf("City %d is cloudy.\n", city);
            break;
        case WEATHER_TYPE_STORMY:
            printf("City %d is stormy.\n", city);
            break;
        case WEATHER_TYPE_SNOWY:
            printf("City %d is snowy.\n", city);
            break;
    }
}

// Function to simulate the weather in a city
void simulate_weather(int city, int weather_type) {
    int change_interval;
    srand(time(NULL) + city);
    change_interval = WEATHER_CHANGE_INTERVAL + rand_int(0, 1000);
    while(1) {
        print_weather(city, weather_type);
        sleep(change_interval);
        weather_type = (weather_type + 1) % NUM_WEATHER_TYPES;
        change_interval = WEATHER_CHANGE_INTERVAL + rand_int(0, 1000);
    }
}

int main() {
    int i;
    srand(time(NULL));
    for(i = 0; i < NUM_CITIES; i++) {
        int weather_type = rand_int(0, NUM_WEATHER_TYPES - 1);
        printf("City %d starts with %s weather.\n", i, weather_type == WEATHER_TYPE_SUNNY? "sunny" : weather_type == WEATHER_TYPE_RAINY? "rainy" : weather_type == WEATHER_TYPE_CLOUDY? "cloudy" : weather_type == WEATHER_TYPE_STORMY? "stormy" : "snowy");
        simulate_weather(i, weather_type);
    }
    return 0;
}