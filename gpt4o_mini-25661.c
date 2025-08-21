//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORECASTS 10
#define MAX_LOCATION_LENGTH 50

typedef enum { SUNNY, RAINY, CLOUDY, STORMY, SNOWY } WeatherType;

typedef struct {
    char location[MAX_LOCATION_LENGTH];
    WeatherType weather;
    int temperature; // In Celsius
    int humidity;    // In percentage (0-100)
    time_t forecast_time; // Time of the forecast
} WeatherForecast;

const char* weatherTypeToString(WeatherType type) {
    switch (type) {
        case SUNNY: return "Sunny";
        case RAINY: return "Rainy";
        case CLOUDY: return "Cloudy";
        case STORMY: return "Stormy";
        case SNOWY: return "Snowy";
        default: return "Unknown";
    }
}

WeatherForecast generateRandomForecast(const char *location) {
    WeatherForecast forecast;
    strncpy(forecast.location, location, MAX_LOCATION_LENGTH - 1);
    forecast.location[MAX_LOCATION_LENGTH - 1] = '\0'; // Ensure null-termination

    forecast.weather = rand() % 5; // Random weather type from 0 to 4
    forecast.temperature = (rand() % 41) - 10; // Random temperature between -10 and 30
    forecast.humidity = rand() % 101; // Random humidity between 0 and 100
    forecast.forecast_time = time(NULL);

    return forecast;
}

void printForecast(const WeatherForecast *forecast) {
    struct tm *forecast_tm = localtime(&forecast->forecast_time);
    char time_buffer[80];
    strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", forecast_tm);

    printf("Location: %s\n", forecast->location);
    printf("Weather: %s\n", weatherTypeToString(forecast->weather));
    printf("Temperature: %d°C\n", forecast->temperature);
    printf("Humidity: %d%%\n", forecast->humidity);
    printf("Forecast Time: %s\n", time_buffer);
}

void generateWeatherReport(const char *location) {
    printf("\nGenerating weather report for %s...\n", location);
    for (int i = 0; i < MAX_FORECASTS; i++) {
        WeatherForecast forecast = generateRandomForecast(location);
        printForecast(&forecast);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    char location[MAX_LOCATION_LENGTH];
    printf("Enter the location for the weather report: ");
    if (fgets(location, sizeof(location), stdin) != NULL) {
        size_t length = strlen(location);
        if (length > 0 && location[length - 1] == '\n') {
            location[length - 1] = '\0'; // Remove newline character
        }
        generateWeatherReport(location);
    } else {
        fprintf(stderr, "Error reading location input.\n");
    }

    return 0;
}