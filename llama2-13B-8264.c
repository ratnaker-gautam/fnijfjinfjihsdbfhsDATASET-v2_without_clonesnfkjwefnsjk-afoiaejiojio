//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WEATHER_MAX_TEMP 40
#define WEATHER_MIN_TEMP -20
#define WEATHER_HUMIDITY_MAX 80
#define WEATHER_HUMIDITY_MIN 20
#define WEATHER_WIND_SPEED_MAX 50
#define WEATHER_WIND_SPEED_MIN 0
#define WEATHER_STORM_CHANCE 0.2

typedef struct {
    int temperature;
    int humidity;
    int wind_speed;
} weather_data_t;

weather_data_t get_weather(void) {
    weather_data_t data;
    data.temperature = (int)(rand() % (WEATHER_MAX_TEMP - WEATHER_MIN_TEMP) + WEATHER_MIN_TEMP);
    data.humidity = (int)(rand() % (WEATHER_HUMIDITY_MAX - WEATHER_HUMIDITY_MIN) + WEATHER_HUMIDITY_MIN);
    data.wind_speed = (int)(rand() % (WEATHER_WIND_SPEED_MAX - WEATHER_WIND_SPEED_MIN) + WEATHER_WIND_SPEED_MIN);
    return data;
}

void print_weather(weather_data_t data) {
    printf("Weather: ");
    if (data.temperature >= WEATHER_MAX_TEMP) {
        printf("Hot!");
    } else if (data.temperature <= WEATHER_MIN_TEMP) {
        printf("Cold!");
    } else {
        printf("%d degrees Celsius", data.temperature);
    }
    printf(" Humidity: %d%%\n", data.humidity);
    if (data.wind_speed > WEATHER_WIND_SPEED_MAX) {
        printf("Wind: Stormy\n");
    } else {
        printf("Wind: %d m/s\n", data.wind_speed);
    }
}

int main(void) {
    srand(time(NULL));
    weather_data_t data = get_weather();
    print_weather(data);
    return 0;
}