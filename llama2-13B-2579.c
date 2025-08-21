//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define constants for weather elements
const int MIN_TEMP = 0; // minimum temperature in degrees Celsius
const int MAX_TEMP = 30; // maximum temperature in degrees Celsius
const int MIN_PRECIP = 0; // minimum precipitation in millimeters
const int MAX_PRECIP = 100; // maximum precipitation in millimeters
const int HOURS_IN_DAY = 24; // number of hours in a day

// Define variables for weather simulation
int current_temperature = 0; // current temperature in degrees Celsius
int current_precipitation = 0; // current precipitation in millimeters
int temperature_change = 0; // change in temperature in degrees Celsius
int precipitation_change = 0; // change in precipitation in millimeters
int hours_elapsed = 0; // number of hours elapsed since last update

// Define function prototypes
void update_weather(); // update weather conditions based on current time and temperature/precipitation thresholds
void print_weather_report(); // print current weather conditions

int main() {
    // initialize weather conditions
    current_temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
    current_precipitation = (rand() % (MAX_PRECIP - MIN_PRECIP + 1)) + MIN_PRECIP;

    // main weather simulation loop
    for (int i = 0; i < HOURS_IN_DAY; i++) {
        update_weather();
        hours_elapsed++;
    }

    // print final weather report
    print_weather_report();

    return 0;
}

void update_weather() {
    // calculate temperature change based on time of day
    if (hours_elapsed >= 6 && hours_elapsed < 12) { // daytime
        temperature_change = (rand() % 10) - 5; // temperature change in degrees Celsius
    } else if (hours_elapsed >= 12 && hours_elapsed < 18) { // afternoon
        temperature_change = (rand() % 10) - 2; // temperature change in degrees Celsius
    } else if (hours_elapsed >= 18 && hours_elapsed < 24) { // evening
        temperature_change = (rand() % 10) + 2; // temperature change in degrees Celsius
    }

    // calculate precipitation change based on time of day and temperature
    if (current_temperature >= 10 && current_temperature <= 20) { // warm temperature range
        precipitation_change = (rand() % 10) - 5; // precipitation change in millimeters
    } else if (current_temperature >= 20 && current_temperature <= 25) { // hot temperature range
        precipitation_change = (rand() % 10) + 5; // precipitation change in millimeters
    }

    // update current temperature and precipitation
    current_temperature += temperature_change;
    current_precipitation += precipitation_change;

    // check for extreme weather conditions
    if (current_temperature < MIN_TEMP || current_temperature > MAX_TEMP) {
        // extreme temperature condition detected, reset current temperature
        current_temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
    }
    if (current_precipitation < MIN_PRECIP || current_precipitation > MAX_PRECIP) {
        // extreme precipitation condition detected, reset current precipitation
        current_precipitation = (rand() % (MAX_PRECIP - MIN_PRECIP + 1)) + MIN_PRECIP;
    }
}

void print_weather_report() {
    printf("Current Weather Report:\n");
    printf("Temperature: %d degrees Celsius\n", current_temperature);
    printf("Precipitation: %d millimeters\n", current_precipitation);
}