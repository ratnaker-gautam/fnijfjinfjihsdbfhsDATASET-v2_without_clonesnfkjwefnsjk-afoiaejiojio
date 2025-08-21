//Code Llama-13B DATASET v1.0 Category: Weather simulation ; Style: retro
/*
 * Retro Weather Simulation Program
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 100
#define MIN_TEMP 0
#define MAX_WIND_SPEED 10
#define MIN_WIND_SPEED 0
#define MAX_RAIN_AMOUNT 100
#define MIN_RAIN_AMOUNT 0
#define MAX_CLOUD_COVER 100
#define MIN_CLOUD_COVER 0

typedef struct {
    int temperature;
    int wind_speed;
    int rain_amount;
    int cloud_cover;
} WeatherData;

void get_weather_data(WeatherData* weather) {
    weather->temperature = rand() % (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
    weather->wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED) + MIN_WIND_SPEED;
    weather->rain_amount = rand() % (MAX_RAIN_AMOUNT - MIN_RAIN_AMOUNT) + MIN_RAIN_AMOUNT;
    weather->cloud_cover = rand() % (MAX_CLOUD_COVER - MIN_CLOUD_COVER) + MIN_CLOUD_COVER;
}

void print_weather_data(WeatherData* weather) {
    printf("Weather Data:\n");
    printf("Temperature: %d\n", weather->temperature);
    printf("Wind Speed: %d\n", weather->wind_speed);
    printf("Rain Amount: %d\n", weather->rain_amount);
    printf("Cloud Cover: %d\n", weather->cloud_cover);
}

int main() {
    srand(time(NULL));

    WeatherData weather;
    get_weather_data(&weather);
    print_weather_data(&weather);

    return 0;
}