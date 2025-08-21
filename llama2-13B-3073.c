//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 25

typedef struct {
    char day[5];
    char month[5];
    int year;
    int hour;
    int minute;
    int temperature_celsius;
    int humidity;
} weather_data_t;

weather_data_t current_weather;

void init_weather() {
    current_weather.day[0] = 'M';
    current_weather.month[0] = 'A';
    current_weather.year = 2023;
    current_weather.hour = 12;
    current_weather.minute = 0;
    current_weather.temperature_celsius = 20;
    current_weather.humidity = 60;
}

void update_weather() {
    current_weather.hour = (current_weather.hour + 1) % 24;
    current_weather.minute = (current_weather.minute + 1) % 60;
    current_weather.temperature_celsius = (current_weather.temperature_celsius + 1) % 30;
    current_weather.humidity = (current_weather.humidity + 1) % 100;
}

void print_weather() {
    printf("Current Weather: %s, %s %d, %02d:%02d\n",
           current_weather.day, current_weather.month, current_weather.year, current_weather.hour, current_weather.minute);
    printf("Temperature: %d°C, Humidity: %d%%\n", current_weather.temperature_celsius, current_weather.humidity);
}

void draw_weather() {
    char weather_symbol[5];
    switch (current_weather.temperature_celsius) {
        case 10: weather_symbol[0] = '🌡'; break;
        case 20: weather_symbol[0] = '☀️'; break;
        case 30: weather_symbol[0] = '🔥'; break;
        default: weather_symbol[0] = '🌫'; break;
    }
    switch (current_weather.humidity) {
        case 0: weather_symbol[1] = '💦'; break;
        case 20: weather_symbol[1] = '😴'; break;
        case 40: weather_symbol[1] = '😓'; break;
        default: weather_symbol[1] = '😳'; break;
    }
    printf("Weather Symbol: %s\n", weather_symbol);
}

int main() {
    srand(time(NULL));
    init_weather();
    while (1) {
        update_weather();
        print_weather();
        draw_weather();
        sleep(1);
    }
    return 0;
}