//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 365
#define NUM_HOURS 24
#define NUM_MINUTES 60

typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    THUNDERSTORM
} WeatherType;

typedef struct {
    WeatherType type;
    int temperature;
    int humidity;
} Weather;

void print_weather(Weather weather) {
    switch (weather.type) {
        case SUNNY:
            printf("It's a bright and sunny day! ");
            break;
        case CLOUDY:
            printf("The sky is covered with clouds. ");
            break;
        case RAINY:
            printf("It's raining outside. ");
            break;
        case THUNDERSTORM:
            printf("There's a thunderstorm brewing. ");
            break;
    }
    printf("The temperature is %d degrees Celsius and the humidity is %d%. ", weather.temperature, weather.humidity);
}

int main() {
    srand(time(NULL));
    int current_day = 1;
    Weather current_weather = {SUNNY, rand() % 30 + 20, rand() % 101};

    while (current_day <= NUM_DAYS) {
        printf("Day %d: ", current_day);
        print_weather(current_weather);
        printf("\n");

        current_weather.type = (WeatherType)(rand() % 4);
        current_weather.temperature = rand() % 41 - 20;
        current_weather.humidity = rand() % 81;

        current_day++;
    }

    return 0;
}