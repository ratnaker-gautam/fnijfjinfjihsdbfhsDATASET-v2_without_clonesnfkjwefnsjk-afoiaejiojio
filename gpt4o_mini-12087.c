//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7

typedef struct {
    char *day;
    float temperature; // in degrees Celsius
    int humidity;      // in percentage
    float windSpeed;   // in km/h
} WeatherData;

const char *daysOfWeek[DAYS_IN_WEEK] = {
    "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"
};

WeatherData generateWeatherData(const char *day) {
    WeatherData data;
    data.day = day;

    // Temperate between -5 to 35 degrees Celsius
    data.temperature = (rand() % 4100 / 100.0) - 5.0;

    // Humidity between 20 to 100 percent
    data.humidity = rand() % 81 + 20;

    // Wind speed between 0 to 100 km/h
    data.windSpeed = (rand() % 10000 / 100.0);

    return data;
}

void printWeatherData(WeatherData data) {
    printf("Weather on %s:\n", data.day);
    printf("  Temperature: %.1f °C\n", data.temperature);
    printf("  Humidity: %d %%\n", data.humidity);
    printf("  Wind Speed: %.1f km/h\n", data.windSpeed);
    printf("-------------------------------\n");
}

void simulateWeeklyWeather() {
    WeatherData weeklyWeather[DAYS_IN_WEEK];
    
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        weeklyWeather[i] = generateWeatherData(daysOfWeek[i]);
    }

    printf("Weekly Weather Forecast:\n");
    printf("-------------------------------\n");
    
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        printWeatherData(weeklyWeather[i]);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate and print the weekly weather
    simulateWeeklyWeather();
    
    return 0;
}