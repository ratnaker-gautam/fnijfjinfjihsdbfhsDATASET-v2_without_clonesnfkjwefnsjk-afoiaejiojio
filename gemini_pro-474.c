//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

// Define the number of cities
#define NUM_CITIES 5

// Define the maximum temperature
#define MAX_TEMP 100

// Define the minimum temperature
#define MIN_TEMP -50

// Define the maximum humidity
#define MAX_HUMIDITY 100

// Define the minimum humidity
#define MIN_HUMIDITY 0

// Define the maximum wind speed
#define MAX_WIND_SPEED 100

// Define the minimum wind speed
#define MIN_WIND_SPEED 0

// Define the structure of a weather station
typedef struct {
    int city;
    int condition;
    int temperature;
    int humidity;
    int wind_speed;
} weather_station;

// Define the array of weather stations
weather_station stations[NUM_CITIES];

// Initialize the weather stations
void init_stations() {
    for (int i = 0; i < NUM_CITIES; i++) {
        stations[i].city = i;
        stations[i].condition = rand() % 4;
        stations[i].temperature = rand() % (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
        stations[i].humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY) + MIN_HUMIDITY;
        stations[i].wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED) + MIN_WIND_SPEED;
    }
}

// Print the weather conditions
void print_stations() {
    for (int i = 0; i < NUM_CITIES; i++) {
        printf("City %d: ", stations[i].city);
        switch (stations[i].condition) {
            case SUNNY:
                printf("Sunny");
                break;
            case CLOUDY:
                printf("Cloudy");
                break;
            case RAINY:
                printf("Rainy");
                break;
            case SNOWY:
                printf("Snowy");
                break;
        }
        printf(", Temperature: %d, Humidity: %d, Wind Speed: %d\n", stations[i].temperature, stations[i].humidity, stations[i].wind_speed);
    }
}

// Update the weather conditions
void update_stations() {
    for (int i = 0; i < NUM_CITIES; i++) {
        // Update the condition
        stations[i].condition = rand() % 4;

        // Update the temperature
        stations[i].temperature += rand() % 10 - 5;

        // Update the humidity
        stations[i].humidity += rand() % 10 - 5;

        // Update the wind speed
        stations[i].wind_speed += rand() % 10 - 5;
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the weather stations
    init_stations();

    // Print the initial weather conditions
    print_stations();

    // Update the weather conditions
    update_stations();

    // Print the updated weather conditions
    print_stations();

    return 0;
}