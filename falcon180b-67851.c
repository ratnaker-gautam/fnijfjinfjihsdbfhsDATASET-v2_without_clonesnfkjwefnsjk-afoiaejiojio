//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 4
#define WEATHER_TYPE_CLOUDY 0
#define WEATHER_TYPE_RAINY 1
#define WEATHER_TYPE_SUNNY 2
#define WEATHER_TYPE_STORMY 3

struct weather_data {
    int temperature;
    int humidity;
    int wind_speed;
    int weather_type;
};

void generate_weather_data(struct weather_data* weather_data) {
    weather_data->temperature = rand() % 50 + 10;
    weather_data->humidity = rand() % 100;
    weather_data->wind_speed = rand() % 20 + 1;
    weather_data->weather_type = rand() % WEATHER_TYPES;
}

void print_weather_data(struct weather_data weather_data) {
    printf("Temperature: %d degrees Celsius\n", weather_data.temperature);
    printf("Humidity: %d%%\n", weather_data.humidity);
    printf("Wind Speed: %d km/h\n", weather_data.wind_speed);

    switch(weather_data.weather_type) {
        case WEATHER_TYPE_CLOUDY:
            printf("Weather Type: Cloudy\n");
            break;
        case WEATHER_TYPE_RAINY:
            printf("Weather Type: Rainy\n");
            break;
        case WEATHER_TYPE_SUNNY:
            printf("Weather Type: Sunny\n");
            break;
        case WEATHER_TYPE_STORMY:
            printf("Weather Type: Stormy\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    struct weather_data current_weather;
    generate_weather_data(&current_weather);

    printf("Current Weather:\n");
    print_weather_data(current_weather);

    return 0;
}