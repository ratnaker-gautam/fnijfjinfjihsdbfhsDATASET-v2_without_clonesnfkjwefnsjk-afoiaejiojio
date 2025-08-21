//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define MAX_DAYS 365

// Structure to hold city information
struct city {
    char name[50];
    int temperature;
    int humidity;
    int wind_speed;
};

// Function to initialize a city with random weather data
void init_city(struct city* city) {
    city->temperature = rand() % 100;
    city->humidity = rand() % 100;
    city->wind_speed = rand() % 50;
}

// Function to print city weather data
void print_city(struct city* city) {
    printf("City: %s\n", city->name);
    printf("Temperature: %d\n", city->temperature);
    printf("Humidity: %d\n", city->humidity);
    printf("Wind Speed: %d\n", city->wind_speed);
}

// Function to simulate one day of weather changes
void simulate_day(struct city* cities, int num_cities) {
    for(int i=0; i<num_cities; i++) {
        cities[i].temperature += rand() % 10 - 5;
        cities[i].humidity += rand() % 10 - 5;
        cities[i].wind_speed += rand() % 10 - 5;
    }
}

// Function to simulate weather changes over multiple days
void simulate_weather(struct city* cities, int num_cities, int num_days) {
    srand(time(NULL));
    for(int i=0; i<num_days; i++) {
        printf("Day %d:\n", i+1);
        for(int j=0; j<num_cities; j++) {
            print_city(&cities[j]);
        }
        simulate_day(cities, num_cities);
    }
}

int main() {
    struct city cities[MAX_CITIES];

    // Initialize cities with random weather data
    for(int i=0; i<MAX_CITIES; i++) {
        init_city(&cities[i]);
    }

    // Simulate weather changes over multiple days
    simulate_weather(cities, MAX_CITIES, MAX_DAYS);

    return 0;
}