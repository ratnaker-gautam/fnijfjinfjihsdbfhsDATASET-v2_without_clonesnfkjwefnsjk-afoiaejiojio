//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30
#define MAX_TEMP 40
#define MIN_TEMP -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_WIND_SPEED 100
#define MIN_WIND_SPEED 0

typedef struct {
    int day;
    float temperature;  // in Celsius
    float humidity;     // percentage
    float wind_speed;   // in km/h
} Weather;

float generate_random_float(float min, float max) {
    return min + (rand() / (RAND_MAX / (max - min)));
}

Weather generate_daily_weather(int day) {
    Weather weather;
    weather.day = day;
    weather.temperature = generate_random_float(MIN_TEMP, MAX_TEMP);
    weather.humidity = generate_random_float(MIN_HUMIDITY, MAX_HUMIDITY);
    weather.wind_speed = generate_random_float(MIN_WIND_SPEED, MAX_WIND_SPEED);
    
    return weather;
}

void print_weather_report(Weather weather) {
    printf("Day %d: ", weather.day);
    printf("Temperature: %.2f °C, ", weather.temperature);
    printf("Humidity: %.2f %%, ", weather.humidity);
    printf("Wind Speed: %.2f km/h\n", weather.wind_speed);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Weather week_weather[DAYS];

    printf("Weather Simulation Report for the Month:\n");
    printf("====================================================\n");

    // Generate daily weather for 30 days
    for (int day = 0; day < DAYS; day++) {
        week_weather[day] = generate_daily_weather(day + 1);
        print_weather_report(week_weather[day]);
    }

    printf("====================================================\n");

    // Analyze and report average weather conditions
    float avg_temp = 0.0, avg_humidity = 0.0, avg_wind_speed = 0.0;
    
    for (int i = 0; i < DAYS; i++) {
        avg_temp += week_weather[i].temperature;
        avg_humidity += week_weather[i].humidity;
        avg_wind_speed += week_weather[i].wind_speed;
    }

    avg_temp /= DAYS;
    avg_humidity /= DAYS;
    avg_wind_speed /= DAYS;

    printf("Average Weather Conditions for the Month:\n");
    printf("-----------------------------------------------------\n");
    printf("Average Temperature: %.2f °C\n", avg_temp);
    printf("Average Humidity: %.2f %%\n", avg_humidity);
    printf("Average Wind Speed: %.2f km/h\n", avg_wind_speed);
    
    return 0;
}