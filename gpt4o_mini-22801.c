//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30
#define MAX_TEMP 35
#define MIN_TEMP -5
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_WIND_SPEED 20
#define MIN_WIND_SPEED 0

typedef struct {
    int day;
    float temperature;
    float humidity;
    float wind_speed;
} Weather;

void generateWeather(Weather *weather) {
    for (int i = 0; i < DAYS; i++) {
        weather[i].day = i + 1;
        weather[i].temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP + (rand() % 100) / 100.0; // random temperature
        weather[i].humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY + (rand() % 100) / 100.0; // random humidity
        weather[i].wind_speed = (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1)) + MIN_WIND_SPEED + (rand() % 100) / 100.0; // random wind speed
    }
}

void printWeatherReport(const Weather *weather) {
    printf("Weather Report for the Month:\n");
    printf("Day\tTemperature (°C)\tHumidity (%%)\tWind Speed (km/h)\n");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < DAYS; i++) {
        printf("%d\t%.2f\t\t\t%.2f\t\t%.2f\n", weather[i].day, weather[i].temperature, weather[i].humidity, weather[i].wind_speed);
    }
}

float calculateAverageTemperature(const Weather *weather) {
    float totalTemperature = 0.0;
    for (int i = 0; i < DAYS; i++) {
        totalTemperature += weather[i].temperature;
    }
    return totalTemperature / DAYS;
}

float calculateAverageHumidity(const Weather *weather) {
    float totalHumidity = 0.0;
    for (int i = 0; i < DAYS; i++) {
        totalHumidity += weather[i].humidity;
    }
    return totalHumidity / DAYS;
}

float calculateAverageWindSpeed(const Weather *weather) {
    float totalWindSpeed = 0.0;
    for (int i = 0; i < DAYS; i++) {
        totalWindSpeed += weather[i].wind_speed;
    }
    return totalWindSpeed / DAYS;
}

void printStatistics(const Weather *weather) {
    printf("\nWeather Statistics for the Month:\n");
    printf("Average Temperature: %.2f °C\n", calculateAverageTemperature(weather));
    printf("Average Humidity: %.2f %%\n", calculateAverageHumidity(weather));
    printf("Average Wind Speed: %.2f km/h\n", calculateAverageWindSpeed(weather));
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Weather weather[DAYS];

    generateWeather(weather);
    printWeatherReport(weather);
    printStatistics(weather);

    return 0;
}