//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_RAIN 100
#define MAX_SNOW 100
#define MAX_LIGHTNING 10
#define MAX_WIND 50

enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY,
    STORMY
} weather;

void draw_weather(char *weather_str) {
    printf("\n%s\n", weather_str);
}

void draw_sky(char *sky_str) {
    printf("Sky: %s\n", sky_str);
}

void draw_temperature(int temperature) {
    printf("Temperature: %d\n", temperature);
}

void draw_humidity(int humidity) {
    printf("Humidity: %d\n", humidity);
}

void draw_wind_speed(int wind_speed) {
    printf("Wind Speed: %d\n", wind_speed);
}

void draw_rain(int rain) {
    printf("Rain: %d\n", rain);
}

void draw_snow(int snow) {
    printf("Snow: %d\n", snow);
}

void draw_lightning(int lightning) {
    printf("Lightning: %d\n", lightning);
}

void draw_weather_conditions() {
    switch(weather) {
        case SUNNY:
            draw_sky("Clear and sunny");
            break;
        case CLOUDY:
            draw_sky("Cloudy");
            break;
        case RAINY:
            draw_sky("Rainy");
            break;
        case SNOWY:
            draw_sky("Snowy");
            break;
        case STORMY:
            draw_sky("Stormy");
            break;
    }
}

void simulate_weather() {
    srand(time(NULL));
    weather = SUNNY;
    int temperature = rand() % 100;
    int humidity = rand() % 100;
    int wind_speed = rand() % MAX_WIND;
    int rain = rand() % MAX_RAIN;
    int snow = rand() % MAX_SNOW;
    int lightning = rand() % MAX_LIGHTNING;
    draw_weather_conditions();
    draw_temperature(temperature);
    draw_humidity(humidity);
    draw_wind_speed(wind_speed);
    draw_rain(rain);
    draw_snow(snow);
    draw_lightning(lightning);
}

int main() {
    int i;
    for(i = 0; i < 10; i++) {
        simulate_weather();
        printf("\n");
    }
    return 0;
}