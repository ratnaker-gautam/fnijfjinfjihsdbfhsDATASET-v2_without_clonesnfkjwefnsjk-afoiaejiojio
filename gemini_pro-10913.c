//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Cloud types
enum CloudType {
    CLEAR,
    FEW,
    SCATTERED,
    BROKEN,
    OVERCAST
};

// Weather conditions
enum WeatherCondition {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
};

// Temperature range
#define MIN_TEMP -20
#define MAX_TEMP 50

// Humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Initialize the simulation
void init_simulation(int *cloud_type, int *weather_condition, double *temperature, double *humidity, double *wind_speed) {
    // Seed the random number generator
    srand(time(NULL));

    // Generate random values for the cloud type, weather condition, temperature, humidity, and wind speed
    *cloud_type = rand() % 5;
    *weather_condition = rand() % 4;
    *temperature = MIN_TEMP + (rand() % (MAX_TEMP - MIN_TEMP + 1)) / 10.0;
    *humidity = MIN_HUMIDITY + (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) / 100.0;
    *wind_speed = MIN_WIND_SPEED + (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1)) / 10.0;
}

// Update the simulation
void update_simulation(int *cloud_type, int *weather_condition, double *temperature, double *humidity, double *wind_speed) {
    // Update the cloud type
    if (rand() % 100 < 10) {  
        *cloud_type = rand() % 5;
    }

    // Update the weather condition
    if (rand() % 100 < 10) {
        *weather_condition = rand() % 4;
    }

    // Update the temperature
    *temperature += (rand() % 5 - 2) / 10.0;

    // Update the humidity
    *humidity += (rand() % 5 - 2) / 100.0;

    // Update the wind speed
    *wind_speed += (rand() % 5 - 2) / 10.0;
}

// Print the simulation results
void print_simulation_results(int cloud_type, int weather_condition, double temperature, double humidity, double wind_speed) {
    // Print the cloud type
    switch (cloud_type) {
        case CLEAR:
            printf("Cloud type: Clear\n");
            break;
        case FEW:
            printf("Cloud type: Few\n");
            break;
        case SCATTERED:
            printf("Cloud type: Scattered\n");
            break;
        case BROKEN:
            printf("Cloud type: Broken\n");
            break;
        case OVERCAST:
            printf("Cloud type: Overcast\n");
            break;
    }

    // Print the weather condition
    switch (weather_condition) {
        case SUNNY:
            printf("Weather condition: Sunny\n");
            break;
        case CLOUDY:
            printf("Weather condition: Cloudy\n");
            break;
        case RAINY:
            printf("Weather condition: Rainy\n");
            break;
        case STORMY:
            printf("Weather condition: Stormy\n");
            break;
    }

    // Print the temperature
    printf("Temperature: %.1f degrees Celsius\n", temperature);

    // Print the humidity
    printf("Humidity: %.1f%%\n", humidity * 100);

    // Print the wind speed
    printf("Wind speed: %.1f km/h\n", wind_speed);
}

// Main function
int main() {
    // Initialize the simulation
    int cloud_type, weather_condition;
    double temperature, humidity, wind_speed;
    init_simulation(&cloud_type, &weather_condition, &temperature, &humidity, &wind_speed);

    // Update the simulation
    for (int i = 0; i < 100; i++) {
        update_simulation(&cloud_type, &weather_condition, &temperature, &humidity, &wind_speed);
    }

    // Print the simulation results
    print_simulation_results(cloud_type, weather_condition, temperature, humidity, wind_speed);

    return 0;
}