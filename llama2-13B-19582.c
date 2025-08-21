//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WEATHER_MAX_TEMP 30
#define WEATHER_MIN_TEMP -20
#define WEATHER_UPDATE_RATE 1000

typedef struct {
    int temperature;
    int humidity;
    int wind_speed;
} weather_t;

weather_t weather[3]; // Array to store current weather conditions

void init_weather(void) {
    int i;
    for (i = 0; i < 3; i++) {
        weather[i].temperature = (rand() % 50) + WEATHER_MIN_TEMP;
        weather[i].humidity = (rand() % 100) + 10;
        weather[i].wind_speed = (rand() % 20) + 5;
    }
}

void update_weather(void) {
    int i;
    for (i = 0; i < 3; i++) {
        weather[i].temperature += (rand() % 5) - 2;
        weather[i].humidity += (rand() % 5) - 2;
        weather[i].wind_speed += (rand() % 5) - 2;
    }
}

void print_weather(void) {
    int i;
    for (i = 0; i < 3; i++) {
        printf("Weather Condition %d:\n", i + 1);
        printf("Temperature: %d degrees Celsius\n", weather[i].temperature);
        printf("Humidity: %d percent\n", weather[i].humidity);
        printf("Wind Speed: %d kilometers per hour\n", weather[i].wind_speed);
    }
}

int main(void) {
    init_weather();

    while (1) {
        update_weather();
        print_weather();
        sleep(WEATHER_UPDATE_RATE);
    }

    return 0;
}