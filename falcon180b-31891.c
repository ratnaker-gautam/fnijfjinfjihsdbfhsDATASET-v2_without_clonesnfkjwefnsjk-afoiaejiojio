//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_DAYS 365

// Define the structure of a city
typedef struct {
    char name[50];
    double latitude;
    double longitude;
    double temperature;
    double humidity;
    double pressure;
} City;

// Function to initialize a city
void init_city(City *city) {
    city->temperature = 20.0;
    city->humidity = 50.0;
    city->pressure = 1013.25;
}

// Function to print a city
void print_city(City *city) {
    printf("City: %s\n", city->name);
    printf("Latitude: %.2f\n", city->latitude);
    printf("Longitude: %.2f\n", city->longitude);
    printf("Temperature: %.2f\n", city->temperature);
    printf("Humidity: %.2f\n", city->humidity);
    printf("Pressure: %.2f\n", city->pressure);
    printf("\n");
}

// Function to generate random weather data for a city
void generate_weather_data(City *city, int day) {
    double temperature_change = (rand() % 5) - 2;
    city->temperature += temperature_change;

    double humidity_change = (rand() % 10) - 5;
    city->humidity += humidity_change;

    double pressure_change = (rand() % 5) - 2;
    city->pressure += pressure_change;
}

// Function to simulate weather for a given number of days
void simulate_weather(City *cities, int num_cities, int num_days) {
    srand(time(NULL));

    for (int i = 0; i < num_cities; i++) {
        init_city(&cities[i]);
        printf("Initial weather data for %s:\n", cities[i].name);
        print_city(&cities[i]);
    }

    for (int day = 1; day <= num_days; day++) {
        printf("Weather data for day %d:\n", day);
        for (int i = 0; i < num_cities; i++) {
            generate_weather_data(&cities[i], day);
            printf("City: %s\n", cities[i].name);
            print_city(&cities[i]);
        }
        printf("\n");
    }
}

int main() {
    City cities[MAX_CITIES];

    // Initialize cities
    for (int i = 0; i < MAX_CITIES; i++) {
        strcpy(cities[i].name, "City");
        cities[i].latitude = (double)i;
        cities[i].longitude = (double)i;
    }

    // Simulate weather for 365 days
    simulate_weather(cities, MAX_CITIES, MAX_DAYS);

    return 0;
}