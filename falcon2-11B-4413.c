//Falcon2-11B DATASET v1.0 Category: Weather simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

// Constants for weather parameters
#define DAYS_PER_YEAR 365
#define MAX_TEMPERATURE 50
#define MIN_TEMPERATURE -30
#define MAX_RAINFALL 1000
#define MIN_RAINFALL 0
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

// Global variables for weather simulation
int current_day;
int current_temperature;
int current_rainfall;
int current_humidity;
int current_year;

// Function to initialize weather simulation
void init_weather() {
    // Set initial values for weather parameters
    current_day = 1;
    current_temperature = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE) + MIN_TEMPERATURE;
    current_rainfall = rand() % (MAX_RAINFALL - MIN_RAINFALL) + MIN_RAINFALL;
    current_humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY) + MIN_HUMIDITY;
    current_year = 1;
}

// Function to simulate weather for one day
void simulate_day() {
    // Update current_day
    current_day++;

    // Check if it's a leap year
    if (current_day == 366 && current_year % 4 == 0) {
        // Increase current_day to 366
        current_day = 366;
    }

    // Update current_temperature based on current_day
    if (current_day % 2 == 0) {
        current_temperature = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE) + MIN_TEMPERATURE;
    } else {
        current_temperature = rand() % (MIN_TEMPERATURE - MAX_TEMPERATURE) + MAX_TEMPERATURE;
    }

    // Update current_rainfall based on current_day
    if (current_day % 3 == 0) {
        current_rainfall = rand() % (MAX_RAINFALL - MIN_RAINFALL) + MIN_RAINFALL;
    } else {
        current_rainfall = 0;
    }

    // Update current_humidity based on current_day
    if (current_day % 4 == 0) {
        current_humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY) + MIN_HUMIDITY;
    } else {
        current_humidity = rand() % (MIN_HUMIDITY - MAX_HUMIDITY) + MAX_HUMIDITY;
    }

    // Print current weather conditions
    printf("It's a beautiful sunny day! The temperature is %d degrees Celsius, the humidity is %d%% and there is no rain.\n", current_temperature, current_humidity);
}

// Main function
int main() {
    // Initialize weather simulation
    init_weather();

    // Simulate weather for 365 days
    for (int i = 1; i <= DAYS_PER_YEAR; i++) {
        simulate_day();
    }

    // Print final weather conditions
    printf("It's a beautiful sunny day! The temperature is %d degrees Celsius, the humidity is %d%% and there is no rain.\n", current_temperature, current_humidity);

    return 0;
}