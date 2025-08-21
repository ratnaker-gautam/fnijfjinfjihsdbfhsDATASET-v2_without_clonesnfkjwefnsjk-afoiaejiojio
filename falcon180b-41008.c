//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_CITIES 10
#define DAYS_PER_WEEK 7

// Data structure to hold weather information
typedef struct {
    char name[20];
    double temperature;
    double humidity;
    double wind_speed;
    double precipitation;
} City;

// Function to generate random weather data
void generate_weather_data(City *cities) {
    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].temperature = rand() % 100 + 1;
        cities[i].humidity = rand() % 100 + 1;
        cities[i].wind_speed = rand() % 100 + 1;
        cities[i].precipitation = rand() % 100 + 1;
    }
}

// Function to print weather data
void print_weather_data(City *cities) {
    printf("City\tTemperature\tHumidity\tWind Speed\tPrecipitation\n");
    for (int i = 0; i < NUM_CITIES; i++) {
        printf("%s\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n", cities[i].name, cities[i].temperature, cities[i].humidity, cities[i].wind_speed, cities[i].precipitation);
    }
}

// Function to simulate weather for a given number of days
void simulate_weather(City *cities, int num_days) {
    for (int i = 0; i < num_days; i++) {
        for (int j = 0; j < NUM_CITIES; j++) {
            // Simulate temperature changes based on the previous day's temperature
            cities[j].temperature = cities[j].temperature + (rand() % 10 - 5);

            // Simulate humidity changes based on the previous day's humidity
            cities[j].humidity = cities[j].humidity + (rand() % 10 - 5);

            // Simulate wind speed changes based on the previous day's wind speed
            cities[j].wind_speed = cities[j].wind_speed + (rand() % 10 - 5);

            // Simulate precipitation changes based on the previous day's precipitation
            cities[j].precipitation = cities[j].precipitation + (rand() % 10 - 5);
        }
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Initialize cities with random weather data
    City cities[NUM_CITIES];
    generate_weather_data(cities);

    // Print initial weather data
    print_weather_data(cities);

    // Simulate weather for a week
    simulate_weather(cities, DAYS_PER_WEEK);

    // Print final weather data
    print_weather_data(cities);

    return 0;
}