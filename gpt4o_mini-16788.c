//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WEATHER_TYPES 5
#define MAX_DAYS 10

typedef enum {
    SUNNY,
    RAINY,
    CLOUDY,
    WINDY,
    STORMY
} WeatherType;

const char *weatherDescriptions[MAX_WEATHER_TYPES] = {
    "Sunny",
    "Rainy",
    "Cloudy",
    "Windy",
    "Stormy"
};

typedef struct {
    int day;
    WeatherType forecast;
    int temperature; // in Celsius
    int humidity;    // percentage
} WeatherData;

void generateWeatherForecast(WeatherData *forecast, int days);
void printWeatherForecast(const WeatherData *forecast, int days);
WeatherType getRandomWeatherType();
int getRandomTemperature();
int getRandomHumidity();
void displayWeatherSummary(const WeatherData *forecast, int days);

int main() {
    srand(time(NULL));
    WeatherData forecast[MAX_DAYS];

    generateWeatherForecast(forecast, MAX_DAYS);
    printWeatherForecast(forecast, MAX_DAYS);
    displayWeatherSummary(forecast, MAX_DAYS);

    return 0;
}

void generateWeatherForecast(WeatherData *forecast, int days) {
    for (int i = 0; i < days; i++) {
        forecast[i].day = i + 1;
        forecast[i].forecast = getRandomWeatherType();
        forecast[i].temperature = getRandomTemperature();
        forecast[i].humidity = getRandomHumidity();
    }
}

void printWeatherForecast(const WeatherData *forecast, int days) {
    printf("Weather Forecast for the Next %d Days:\n", days);
    printf("----------------------------------------------------\n");
    printf("Day\tWeather\t\tTemperature (°C)\tHumidity (%%)\n");
    printf("----------------------------------------------------\n");

    for (int i = 0; i < days; i++) {
        printf("%d\t%-10s\t%d\t\t\t%d\n",
               forecast[i].day,
               weatherDescriptions[forecast[i].forecast],
               forecast[i].temperature,
               forecast[i].humidity);
    }
    printf("----------------------------------------------------\n");
}

WeatherType getRandomWeatherType() {
    return (WeatherType)(rand() % MAX_WEATHER_TYPES);
}

int getRandomTemperature() {
    return (rand() % 31) + 10; // Random temperature between 10°C and 40°C
}

int getRandomHumidity() {
    return rand() % 101; // Random humidity between 0% and 100%
}

void displayWeatherSummary(const WeatherData *forecast, int days) {
    int sunnyDays = 0, rainyDays = 0, cloudyDays = 0, windyDays = 0, stormyDays = 0;
    int totalTemp = 0, totalHumidity = 0;

    for (int i = 0; i < days; i++) {
        switch (forecast[i].forecast) {
            case SUNNY: sunnyDays++; break;
            case RAINY: rainyDays++; break;
            case CLOUDY: cloudyDays++; break;
            case WINDY: windyDays++; break;
            case STORMY: stormyDays++; break;
        }
        totalTemp += forecast[i].temperature;
        totalHumidity += forecast[i].humidity;
    }

    printf("\nWeather Summary:\n");
    printf("----------------------------------------------------\n");
    printf("Total Days: %d\n", days);
    printf("Sunny Days: %d\n", sunnyDays);
    printf("Rainy Days: %d\n", rainyDays);
    printf("Cloudy Days: %d\n", cloudyDays);
    printf("Windy Days: %d\n", windyDays);
    printf("Stormy Days: %d\n", stormyDays);
    printf("Average Temperature: %.2f°C\n", totalTemp / (float)days);
    printf("Average Humidity: %.2f%%\n", totalHumidity / (float)days);
    printf("----------------------------------------------------\n");
}