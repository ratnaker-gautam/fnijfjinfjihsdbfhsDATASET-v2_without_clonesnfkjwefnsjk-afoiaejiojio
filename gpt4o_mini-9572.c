//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_DAYS 30
#define MAX_WEATHER_TYPES 4

const char *weather_types[] = {
    "Sunny",
    "Rainy",
    "Cloudy",
    "Stormy"
};

typedef struct {
    int day;
    char weather[20];
    float temperature; // temperature in Celsius
} WeatherDay;

void generate_weather(WeatherDay *day) {
    // Assign a random weather type
    int weather_index = rand() % MAX_WEATHER_TYPES;
    strcpy(day->weather, weather_types[weather_index]);

    // Generate a random temperature based on the weather type
    switch (weather_index) {
        case 0: // Sunny
            day->temperature = (rand() % 21) + 20.0; // 20 to 40 degrees
            break;
        case 1: // Rainy
            day->temperature = (rand() % 11) + 10.0; // 10 to 20 degrees
            break;
        case 2: // Cloudy
            day->temperature = (rand() % 11) + 15.0; // 15 to 25 degrees
            break;
        case 3: // Stormy
            day->temperature = (rand() % 11) + 5.0; // 5 to 15 degrees
            break;
    }
}

void display_weather_forecast(WeatherDay *forecast, int total_days) {
    printf("Weather Forecast for the Next %d Days:\n", total_days);
    printf("----------------------------------------------------\n");
    printf("Day\tWeather\t\tTemperature (°C)\n");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < total_days; i++) {
        printf("%d\t%s\t\t%.1f\n", forecast[i].day, forecast[i].weather, forecast[i].temperature);
    }
    printf("----------------------------------------------------\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    WeatherDay forecast[MAX_DAYS];

    // Create a weather forecast for the next 30 days
    for (int i = 0; i < MAX_DAYS; i++) {
        forecast[i].day = i + 1; // Days start from 1 to 30
        generate_weather(&forecast[i]);
    }

    display_weather_forecast(forecast, MAX_DAYS);
    
    return 0;
}