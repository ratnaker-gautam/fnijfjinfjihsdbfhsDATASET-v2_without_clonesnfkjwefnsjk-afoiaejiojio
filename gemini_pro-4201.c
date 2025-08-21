//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialize an array of weather conditions
const char *weatherConditions[] = {
    "Sunny",
    "Partly Cloudy",
    "Mostly Cloudy",
    "Overcast",
    "Drizzle",
    "Light Rain",
    "Moderate Rain",
    "Heavy Rain",
    "Thunderstorms",
    "Snow",
    "Sleet",
    "Hail"
};

// Initialize an array of temperature ranges
const int temperatureRanges[] = {
    -20, // Minimum temperature in Celsius
    40 // Maximum temperature in Celsius
};

// Initialize an array of humidity ranges
const int humidityRanges[] = {
    0, // Minimum humidity in percent
    100 // Maximum humidity in percent
};

// Initialize an array of wind speed ranges
const int windSpeedRanges[] = {
    0, // Minimum wind speed in kilometers per hour
    100 // Maximum wind speed in kilometers per hour
};

// Function to generate a random weather condition
const char *generateWeatherCondition() {
    srand(time(NULL));
    return weatherConditions[rand() % (sizeof(weatherConditions) / sizeof(weatherConditions[0]))];
}

// Function to generate a random temperature
int generateTemperature() {
    srand(time(NULL));
    return temperatureRanges[0] + rand() % (temperatureRanges[1] - temperatureRanges[0] + 1);
}

// Function to generate a random humidity
int generateHumidity() {
    srand(time(NULL));
    return humidityRanges[0] + rand() % (humidityRanges[1] - humidityRanges[0] + 1);
}

// Function to generate a random wind speed
int generateWindSpeed() {
    srand(time(NULL));
    return windSpeedRanges[0] + rand() % (windSpeedRanges[1] - windSpeedRanges[0] + 1);
}

// Function to print the weather simulation
void printWeatherSimulation() {
    printf("Thank you for using our weather simulation program!\n\n");
    printf("Today's weather is %s, with a temperature of %d degrees Celsius, a humidity of %d%%, and a wind speed of %d kilometers per hour.\n\n",
        generateWeatherCondition(), generateTemperature(), generateHumidity(), generateWindSpeed());
    printf("We hope you have a wonderful day!\n");
}

// Main function
int main() {
    printWeatherSimulation();
    return 0;
}