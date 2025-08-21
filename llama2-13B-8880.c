//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define DAY_LENGTH 86400  // number of seconds in a day
#define SUN_ANGLE 45.0   // angle of sun in degrees
#define CLOUD_COVERAGE 0.5   // probability of cloud coverage

typedef struct {
    int day;  // current day of the year
    int hour;  // current hour of the day
    int minute;  // current minute of the hour
    int second;  // current second of the minute
    double temperature;  // current temperature in Celsius
    double humidity;  // current humidity as a percentage
    double wind_speed;  // current wind speed in meters per second
    double cloud_coverage;  // current cloud coverage as a percentage
} weather_data_t;

weather_data_t get_weather_data(void) {
    weather_data_t data;
    data.day = (int)time(NULL) / DAY_LENGTH * DAY_LENGTH;
    data.hour = (int)time(NULL) % DAY_LENGTH;
    data.minute = (int)(time(NULL) % DAY_LENGTH) % 60;
    data.second = (int)(time(NULL) % DAY_LENGTH) % 60;
    data.temperature = (double)random() / RAND_MAX * 10.0 + 10.0;  // generate random temperature between 10°C and 30°C
    data.humidity = (double)random() / RAND_MAX * 100.0 + 50.0;  // generate random humidity between 50% and 100%
    data.wind_speed = (double)random() / RAND_MAX * 5.0 + 2.5;  // generate random wind speed between 2.5 m/s and 7.5 m/s
    data.cloud_coverage = (double)random() / RAND_MAX * 100.0 + CLOUD_COVERAGE;  // generate random cloud coverage between 0% and 100%
    return data;
}

void print_weather(weather_data_t data) {
    printf("Current weather conditions:\n");
    printf("Day: %d\n", data.day);
    printf("Hour: %d\n", data.hour);
    printf("Minute: %d\n", data.minute);
    printf("Second: %d\n", data.second);
    printf("Temperature: %f°C\n", data.temperature);
    printf("Humidity: %f%%\n", data.humidity);
    printf("Wind speed: %f m/s\n", data.wind_speed);
    printf("Cloud coverage: %f%%\n", data.cloud_coverage);
}

int main(void) {
    weather_data_t data = get_weather_data();
    print_weather(data);
    return 0;
}