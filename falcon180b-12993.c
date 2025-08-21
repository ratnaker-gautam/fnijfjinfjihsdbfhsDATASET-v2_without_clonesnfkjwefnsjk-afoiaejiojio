//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MAX_HOURS 24
#define MAX_MINUTES 60
#define MAX_SECONDS 60
#define MIN_TEMP -50
#define MAX_TEMP 50
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 50
#define MIN_AIR_PRESSURE 800
#define MAX_AIR_PRESSURE 1200
#define MIN_CLOUDINESS 0
#define MAX_CLOUDINESS 100

typedef struct {
    int day;
    int hour;
    int minute;
    int second;
    float temperature;
    float humidity;
    float windSpeed;
    float airPressure;
    float cloudiness;
} Weather;

void generateRandomWeather(Weather* weather) {
    srand(time(NULL));
    weather->temperature = MIN_TEMP + rand() % (MAX_TEMP - MIN_TEMP + 1);
    weather->humidity = MIN_HUMIDITY + rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1);
    weather->windSpeed = MIN_WIND_SPEED + rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1);
    weather->airPressure = MIN_AIR_PRESSURE + rand() % (MAX_AIR_PRESSURE - MIN_AIR_PRESSURE + 1);
    weather->cloudiness = MIN_CLOUDINESS + rand() % (MAX_CLOUDINESS - MIN_CLOUDINESS + 1);
}

void printWeather(Weather weather) {
    printf("Day: %d\n", weather.day);
    printf("Hour: %d\n", weather.hour);
    printf("Minute: %d\n", weather.minute);
    printf("Second: %d\n", weather.second);
    printf("Temperature: %.2f°C\n", weather.temperature);
    printf("Humidity: %.2f%%\n", weather.humidity);
    printf("Wind Speed: %.2f m/s\n", weather.windSpeed);
    printf("Air Pressure: %.2f hPa\n", weather.airPressure);
    printf("Cloudiness: %.2f%%\n", weather.cloudiness);
}

int main() {
    Weather currentWeather;
    int totalDays = 0;

    while (totalDays < MAX_DAYS) {
        generateRandomWeather(&currentWeather);
        printWeather(currentWeather);
        totalDays++;
        sleep(1);
    }

    return 0;
}