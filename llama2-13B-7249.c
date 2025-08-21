//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5
#define DAYS_IN_WEEK 7
#define HOURS_IN_DAY 24

typedef struct {
    int day;
    int hour;
    int temperature;
    int humidity;
    char weather[WEATHER_TYPES][50];
} weather_data_t;

weather_data_t current_weather;

void init_weather() {
    current_weather.day = 1;
    current_weather.hour = 0;
    current_weather.temperature = (rand() % 100) - 50;
    current_weather.humidity = (rand() % 100) - 50;
    sprintf(current_weather.weather[0], "Sunny");
    sprintf(current_weather.weather[1], "Partly Cloudy");
    sprintf(current_weather.weather[2], "Rainy");
    sprintf(current_weather.weather[3], "Windy");
    sprintf(current_weather.weather[4], "Thunderstorm");
}

void update_weather() {
    int new_day = (current_weather.day + 1) % DAYS_IN_WEEK;
    int new_hour = (current_weather.hour + 1) % HOURS_IN_DAY;
    int new_temperature = (rand() % 100) - 50;
    int new_humidity = (rand() % 100) - 50;

    if (new_day == 0) {
        new_day = 7;
    }

    if (new_hour == 0) {
        new_hour = 24;
    }

    current_weather.day = new_day;
    current_weather.hour = new_hour;
    current_weather.temperature = new_temperature;
    current_weather.humidity = new_humidity;

    // Update weather conditions based on time of day and day of the week
    if (current_weather.hour < 12) {
        strcpy(current_weather.weather[0], "Morning");
    } else if (current_weather.hour < 18) {
        strcpy(current_weather.weather[0], "Afternoon");
    } else {
        strcpy(current_weather.weather[0], "Evening");
    }

    if (current_weather.day == 1) {
        strcpy(current_weather.weather[1], "Monday");
    } else if (current_weather.day == 2) {
        strcpy(current_weather.weather[1], "Tuesday");
    } else if (current_weather.day == 3) {
        strcpy(current_weather.weather[1], "Wednesday");
    } else if (current_weather.day == 4) {
        strcpy(current_weather.weather[1], "Thursday");
    } else if (current_weather.day == 5) {
        strcpy(current_weather.weather[1], "Friday");
    } else {
        strcpy(current_weather.weather[1], "Saturday");
    }
}

void print_weather() {
    printf("Current Weather: \n");
    printf("Day: %d\n", current_weather.day);
    printf("Hour: %d\n", current_weather.hour);
    printf("Temperature: %d\n", current_weather.temperature);
    printf("Humidity: %d\n", current_weather.humidity);
    printf("Weather: %s\n", current_weather.weather[0]);
}

int main() {
    srand(time(NULL));
    init_weather();

    while (1) {
        update_weather();
        print_weather();
    }

    return 0;
}