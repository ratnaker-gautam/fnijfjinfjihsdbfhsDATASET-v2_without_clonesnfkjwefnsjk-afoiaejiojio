//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159
#define RAD_TO_DEG(x) (x * 180 / PI)

// Define the number of variables and their ranges
#define DAYS 365
#define HOURS 24
#define MINUTES 60
#define SECONDS 60
#define TEMP_MIN 0
#define TEMP_MAX 50
#define HUMIDITY_MIN 0
#define HUMIDITY_MAX 100
#define WIND_SPEED_MIN 0
#define WIND_SPEED_MAX 50

// Define the weather data structure
typedef struct {
    int day;
    int hour;
    int minute;
    int second;
    float temperature;
    float humidity;
    float windSpeed;
} weather_t;

// Define the weather simulation function
weather_t simulateWeather(int day, int hour, int minute, int second) {
    weather_t weather;

    // Calculate the temperature based on the time of day and season
    if (day == 1 && hour == 12 && minute == 0) {
        weather.temperature = TEMP_MAX;
    } else if (day == 21 && hour == 12 && minute == 0) {
        weather.temperature = TEMP_MIN;
    } else {
        weather.temperature = (hour * 2 + minute / 2) / 10;
    }

    // Calculate the humidity based on the temperature and season
    if (weather.temperature > 20) {
        weather.humidity = (weather.temperature - 20) / 10;
    } else {
        weather.humidity = (weather.temperature + 20) / 10;
    }

    // Calculate the wind speed based on the season and location
    if (day == 1 && hour == 12 && minute == 0) {
        weather.windSpeed = WIND_SPEED_MAX;
    } else {
        weather.windSpeed = (weather.temperature - 20) / 10;
    }

    return weather;
}

int main() {
    weather_t weather;

    // Simulate a year of weather data
    for (int i = 0; i < DAYS; i++) {
        for (int j = 0; j < HOURS; j++) {
            for (int k = 0; k < MINUTES; k++) {
                weather = simulateWeather(i, j, k, 0);
                printf("Weather on %d-%d-%d at %d:%d:%d: Temperature is %f, Humidity is %f, Wind Speed is %f\n",
                       i, j, k, weather.hour, weather.minute, weather.second, weather.temperature, weather.humidity, weather.windSpeed);
            }
        }
    }

    return 0;
}