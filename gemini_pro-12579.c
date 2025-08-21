//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: puzzling
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

#define CLOUDCOVER_MAX 10
#define TEMPERATURE_MAX 40
#define TEMPERATURE_MIN 0
#define WINDSPEED_MAX 20
#define WINDSPEED_MIN 0
#define HUMIDITY_MAX 100
#define HUMIDITY_MIN 0
#define PRECIPITATION_MAX 10
#define PRECIPITATION_MIN 0

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate random weather data
    int cloudCover = rand() % CLOUDCOVER_MAX;
    int temperature = rand() % (TEMPERATURE_MAX - TEMPERATURE_MIN + 1) + TEMPERATURE_MIN;
    int windSpeed = rand() % (WINDSPEED_MAX - WINDSPEED_MIN + 1) + WINDSPEED_MIN;
    int humidity = rand() % (HUMIDITY_MAX - HUMIDITY_MIN + 1) + HUMIDITY_MIN;
    int precipitation = rand() % (PRECIPITATION_MAX - PRECIPITATION_MIN + 1) + PRECIPITATION_MIN;

    // Print the weather data to the console
    printf("Cloud cover: %d%%\n", cloudCover);
    printf("Temperature: %d degrees Celsius\n", temperature);
    printf("Wind speed: %d km/h\n", windSpeed);
    printf("Humidity: %d%%\n", humidity);
    printf("Precipitation: %d mm\n", precipitation);

    // Determine the weather conditions
    char *weatherConditions;
    if (precipitation >= 5) {
        weatherConditions = "Rainy";
    } else if (cloudCover >= 7) {
        weatherConditions = "Cloudy";
    } else if (temperature >= 25) {
        weatherConditions = "Hot";
    } else if (temperature <= 10) {
        weatherConditions = "Cold";
    } else {
        weatherConditions = "Mild";
    }

    // Print the weather conditions to the console
    printf("Weather conditions: %s\n", weatherConditions);

    return 0;
}