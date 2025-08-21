//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WEATHER 5
#define MAX_DAYS 365

struct weather {
    char name[20];
    int temperature;
    int humidity;
    int wind_speed;
    int precipitation;
};

struct weather weather_data[MAX_WEATHER] = {
    {"Sunny", 25, 50, 5, 0},
    {"Rainy", 15, 80, 10, 20},
    {"Cloudy", 20, 65, 5, 10},
    {"Stormy", 10, 90, 20, 50},
    {"Foggy", 5, 95, 0, 0}
};

int main() {
    int days = 0;
    int current_weather = 0;
    int current_temperature = 0;
    int current_humidity = 0;
    int current_wind_speed = 0;
    int current_precipitation = 0;

    srand(time(NULL));
    current_weather = rand() % MAX_WEATHER;

    while (days < MAX_DAYS) {
        printf("Day %d:\n", days + 1);
        printf("Weather: %s\n", weather_data[current_weather].name);
        printf("Temperature: %d degrees Celsius\n", weather_data[current_weather].temperature);
        printf("Humidity: %d%%\n", weather_data[current_weather].humidity);
        printf("Wind speed: %d km/h\n", weather_data[current_weather].wind_speed);
        printf("Precipitation: %d mm\n", weather_data[current_weather].precipitation);
        printf("\n");

        days++;

        if (days % 7 == 0) { // Change weather every week
            current_weather = rand() % MAX_WEATHER;
        }
    }

    return 0;
}