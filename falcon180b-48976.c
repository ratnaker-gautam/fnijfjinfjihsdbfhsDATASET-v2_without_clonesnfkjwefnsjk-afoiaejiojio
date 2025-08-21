//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define RAIN_CHANCE 30
#define SUN_CHANCE 20
#define CLOUD_CHANCE 50
#define LIGHTNING_CHANCE 5

enum weather_type {
    SUNNY,
    CLOUDY,
    RAINY,
    THUNDERSTORM
};

struct weather_data {
    enum weather_type type;
    int temperature;
    int humidity;
    int wind_speed;
};

void generate_weather(struct weather_data *weather) {
    weather->type = SUNNY;
    weather->temperature = rand() % 100;
    weather->humidity = rand() % 100;
    weather->wind_speed = rand() % 50;
}

void print_weather(struct weather_data weather) {
    switch(weather.type) {
        case SUNNY:
            printf("The weather is sunny with a temperature of %d degrees Celsius, "
                   "humidity of %d%% and wind speed of %d km/h.\n",
                   weather.temperature, weather.humidity, weather.wind_speed);
            break;
        case CLOUDY:
            printf("The weather is cloudy with a temperature of %d degrees Celsius, "
                   "humidity of %d%% and wind speed of %d km/h.\n",
                   weather.temperature, weather.humidity, weather.wind_speed);
            break;
        case RAINY:
            printf("The weather is rainy with a temperature of %d degrees Celsius, "
                   "humidity of %d%% and wind speed of %d km/h.\n",
                   weather.temperature, weather.humidity, weather.wind_speed);
            break;
        case THUNDERSTORM:
            printf("The weather is a thunderstorm with a temperature of %d degrees Celsius, "
                   "humidity of %d%% and wind speed of %d km/h.\n",
                   weather.temperature, weather.humidity, weather.wind_speed);
            break;
    }
}

int main() {
    srand(time(NULL));
    struct weather_data weather;
    generate_weather(&weather);
    print_weather(weather);
    return 0;
}