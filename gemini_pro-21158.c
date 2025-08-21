//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 100
#define MIN_TEMP 0
#define TEMP_RANGE (MAX_TEMP - MIN_TEMP)
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define HUMIDITY_RANGE (MAX_HUMIDITY - MIN_HUMIDITY)
#define MAX_WIND_SPEED 100
#define MIN_WIND_SPEED 0
#define WIND_SPEED_RANGE (MAX_WIND_SPEED - MIN_WIND_SPEED)

typedef struct {
    int day;
    int temp;
    int humidity;
    int wind_speed;
} WeatherData;

WeatherData generate_weather_data(int day) {
    WeatherData weather_data;
    weather_data.day = day;
    weather_data.temp = (rand() % TEMP_RANGE) + MIN_TEMP;
    weather_data.humidity = (rand() % HUMIDITY_RANGE) + MIN_HUMIDITY;
    weather_data.wind_speed = (rand() % WIND_SPEED_RANGE) + MIN_WIND_SPEED;
    return weather_data;
}

void print_weather_data(WeatherData weather_data) {
    printf("Day: %d\n", weather_data.day);
    printf("Temp: %d\n", weather_data.temp);
    printf("Humidity: %d\n", weather_data.humidity);
    printf("Wind speed: %d\n", weather_data.wind_speed);
}

void simulate_weather(int day) {
    if (day == 0) {
        return;
    } else {
        WeatherData weather_data = generate_weather_data(day);
        print_weather_data(weather_data);
        simulate_weather(day - 1);
    }
}

int main() {
    srand(time(NULL));
    simulate_weather(10);
    return 0;
}