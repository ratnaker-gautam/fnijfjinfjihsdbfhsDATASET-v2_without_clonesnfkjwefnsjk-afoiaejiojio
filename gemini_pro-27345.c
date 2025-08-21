//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DAYS 365
#define MAX_CITIES 100

// Weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

// City struct
typedef struct {
    char name[50];
    int temperature;
    int weather_condition;
} City;

// Function to generate random weather conditions
int generate_weather_condition() {
    int r = rand() % 4;
    return r;
}

// Function to generate random temperature
int generate_temperature() {
    int r = rand() % 50;
    return r;
}

// Function to print weather conditions
char *print_weather_condition(int condition) {
    switch (condition) {
        case SUNNY:
            return "Sunny";
        case CLOUDY:
            return "Cloudy";
        case RAINY:
            return "Rainy";
        case SNOWY:
            return "Snowy";
        default:
            return "Unknown";
    }
}

// Function to simulate weather for a single city
void simulate_weather(City *city) {
    // Generate random weather conditions and temperature
    city->weather_condition = generate_weather_condition();
    city->temperature = generate_temperature();
}

// Function to simulate weather for all cities
void simulate_weather_all(City cities[], int num_cities) {
    for (int i = 0; i < num_cities; i++) {
        simulate_weather(&cities[i]);
    }
}

// Function to print weather forecast
void print_weather_forecast(City cities[], int num_cities) {
    printf("Weather Forecast:\n");
    for (int i = 0; i < num_cities; i++) {
        printf("%s: %s, %d degrees Celsius\n", cities[i].name, print_weather_condition(cities[i].weather_condition), cities[i].temperature);
    }
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Create an array of cities
    City cities[MAX_CITIES];

    // Initialize city names
    strcpy(cities[0].name, "New York");
    strcpy(cities[1].name, "London");
    strcpy(cities[2].name, "Paris");
    strcpy(cities[3].name, "Tokyo");
    strcpy(cities[4].name, "Sydney");

    // Simulate weather for all cities
    simulate_weather_all(cities, MAX_CITIES);

    // Print weather forecast
    print_weather_forecast(cities, MAX_CITIES);

    return 0;
}