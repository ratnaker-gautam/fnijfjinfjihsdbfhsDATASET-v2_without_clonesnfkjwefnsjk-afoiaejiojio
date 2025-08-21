//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables for weather simulation
float temperature;
float humidity;
float wind_speed;
float precipitation;

// Function prototypes
void initialize_weather();
void update_weather();
void print_weather();

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    // Initialize the weather conditions
    initialize_weather();

    // Simulate weather changes every 5 minutes
    while (1) {
        update_weather();
        print_weather();
        sleep(300); // Sleep for 5 minutes (300 seconds)
    }

    return 0;
}

void initialize_weather() {
    temperature = rand() % 30 + 10; // Random temperature between 10 and 40 degrees Celsius
    humidity = rand() % 100; // Random humidity between 0 and 100%
    wind_speed = rand() % 10 + 1; // Random wind speed between 1 and 10 meters/second
    precipitation = rand() % 2; // Random precipitation (0 for none, 1 for rain)
}

void update_weather() {
    // Update temperature based on time of day and weather conditions
    if (temperature < 20 && precipitation == 0) {
        temperature++;
    } else if (temperature > 25 && precipitation == 0) {
        temperature--;
    } else if (precipitation == 1) {
        temperature--;
    }

    // Update humidity based on time of day and weather conditions
    if (humidity < 50 && precipitation == 0) {
        humidity++;
    } else if (humidity > 60 && precipitation == 0) {
        humidity--;
    } else if (precipitation == 1) {
        humidity++;
    }

    // Update wind speed based on time of day and weather conditions
    if (wind_speed < 5 && precipitation == 0) {
        wind_speed++;
    } else if (wind_speed > 7 && precipitation == 0) {
        wind_speed--;
    } else if (precipitation == 1) {
        wind_speed--;
    }

    // Update precipitation based on time of day and weather conditions
    if (precipitation == 0 && temperature > 25 && humidity > 60) {
        precipitation = 1;
    } else if (precipitation == 1 && temperature < 20 && humidity < 50) {
        precipitation = 0;
    }
}

void print_weather() {
    printf("Current weather conditions:\n");
    printf("Temperature: %.1f degrees Celsius\n", temperature);
    printf("Humidity: %.0f%%\n", humidity);
    printf("Wind speed: %.1f meters/second\n", wind_speed);
    if (precipitation == 1) {
        printf("Precipitation: Rain\n");
    } else {
        printf("Precipitation: None\n");
    }
}