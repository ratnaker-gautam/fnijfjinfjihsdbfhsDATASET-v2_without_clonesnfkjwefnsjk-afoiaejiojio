//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define DAY_LENGTH 86400  // 24 hours in seconds
#define WIND_SPEED 20.0   // default wind speed in m/s
#define PI 3.14159      // mathematical constant pi

typedef struct {
    int day;         // current day of the year
    int hour;        // current hour of the day
    int minute;     // current minute of the hour
    int second;    // current second of the minute
    float temperature;  // current temperature in Celsius
    float humidity;   // current humidity as a percentage
    float wind_speed; // current wind speed in m/s
} weather_data_t;

weather_data_t weather; // global weather data structure

void init_weather(void) {
    weather.day = 1;   // initialize day to 1 (January 1)
    weather.hour = 0;   // initialize hour to 0 (midnight)
    weather.minute = 0;  // initialize minute to 0 (midnight)
    weather.second = 0; // initialize second to 0 (midnight)
    weather.temperature = 20.0; // initialize temperature to 20°C
    weather.humidity = 60.0;  // initialize humidity to 60%
    weather.wind_speed = WIND_SPEED; // initialize wind speed to 20 m/s
}

void update_weather(void) {
    // update current time
    weather.hour += 1;
    if (weather.hour > 24) {
        weather.hour = 0;
        weather.day += 1;
    }
    // update current temperature
    weather.temperature = (weather.temperature + (rand() % 10 - 5)) / 10;
    // update current humidity
    weather.humidity = (weather.humidity + (rand() % 10 - 5)) / 10;
    // update current wind speed
    weather.wind_speed = (weather.wind_speed + (rand() % 10 - 5)) / 10;
}

void print_weather(void) {
    printf("Current Weather:\n");
    printf("  Day: %d\n", weather.day);
    printf("  Hour: %d\n", weather.hour);
    printf("  Minute: %d\n", weather.minute);
    printf("  Second: %d\n", weather.second);
    printf("  Temperature: %f°C\n", weather.temperature);
    printf("  Humidity: %f%%\n", weather.humidity);
    printf("  Wind Speed: %f m/s\n", weather.wind_speed);
}

int main(void) {
    init_weather();
    while (1) {
        update_weather();
        print_weather();
        sleep(60);  // update every minute
    }
    return 0;
}