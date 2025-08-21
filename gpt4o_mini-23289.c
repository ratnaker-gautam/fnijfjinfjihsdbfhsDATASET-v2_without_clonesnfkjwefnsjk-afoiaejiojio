//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30
#define MAX_TEMPERATURE 35
#define MIN_TEMPERATURE -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_WIND_SPEED 20
#define MIN_WIND_SPEED 0

typedef struct {
    int day;
    float temperature;
    float humidity;
    float windSpeed;
} Weather;

void generateWeatherData(Weather* forecast) {
    srand(time(0));
    for (int i = 0; i < DAYS; i++) {
        forecast[i].day = i + 1;
        forecast[i].temperature = (rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1)) + MIN_TEMPERATURE + ((float) rand() / RAND_MAX);
        forecast[i].humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY + ((float) rand() / RAND_MAX);
        forecast[i].windSpeed = (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1)) + MIN_WIND_SPEED + ((float) rand() / RAND_MAX);
    }
}

void printWeatherData(Weather* forecast) {
    printf("Day\tTemperature (°C)\tHumidity (%%)\tWind Speed (km/h)\n");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < DAYS; i++) {
        printf("%d\t%.2f\t\t\t%.2f\t\t%.2f\n", forecast[i].day, forecast[i].temperature, forecast[i].humidity, forecast[i].windSpeed);
    }
}

void analyzeWeather(Weather* forecast) {
    float avgTemp = 0, avgHumidity = 0, avgWindSpeed = 0;
    float maxTemp = MIN_TEMPERATURE, minTemp = MAX_TEMPERATURE;
    
    for (int i = 0; i < DAYS; i++) {
        avgTemp += forecast[i].temperature;
        avgHumidity += forecast[i].humidity;
        avgWindSpeed += forecast[i].windSpeed;

        if (forecast[i].temperature > maxTemp) maxTemp = forecast[i].temperature;
        if (forecast[i].temperature < minTemp) minTemp = forecast[i].temperature;
    }
    
    avgTemp /= DAYS;
    avgHumidity /= DAYS;
    avgWindSpeed /= DAYS;

    printf("\nWeather Analysis:\n");
    printf("Average Temperature: %.2f °C\n", avgTemp);
    printf("Maximum Temperature: %.2f °C\n", maxTemp);
    printf("Minimum Temperature: %.2f °C\n", minTemp);
    printf("Average Humidity: %.2f %%\n", avgHumidity);
    printf("Average Wind Speed: %.2f km/h\n", avgWindSpeed);
}

int main() {
    Weather forecast[DAYS];

    generateWeatherData(forecast);
    printWeatherData(forecast);
    analyzeWeather(forecast);

    return 0;
}