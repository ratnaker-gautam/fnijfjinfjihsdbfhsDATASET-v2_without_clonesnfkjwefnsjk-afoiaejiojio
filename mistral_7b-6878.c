//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOCATION_COUNT 5
#define WEATHER_TYPE_COUNT 5
#define MIN_TEMP 0
#define MAX_TEMP 30
#define MIN_RAIN 0
#define MAX_RAIN 100

typedef struct {
    char city[20];
    int temperature;
    int rainfall;
} Location;

typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY,
    THUNDERSTORM
} WeatherType;

void print_weather(WeatherType weather) {
    switch (weather) {
        case SUNNY:
            printf("Sunny\n");
            break;
        case CLOUDY:
            printf("Cloudy\n");
            break;
        case RAINY:
            printf("Rainy\n");
            break;
        case SNOWY:
            printf("Snowy\n");
            break;
        case THUNDERSTORM:
            printf("Thunderstorm\n");
            break;
    }
}

Location generate_location() {
    Location location;
    strcpy(location.city, "City");
    location.temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    location.rainfall = rand() % (MAX_RAIN - MIN_RAIN + 1) + MIN_RAIN;
    return location;
}

WeatherType generate_weather() {
    return (WeatherType)(rand() % WEATHER_TYPE_COUNT);
}

int main() {
    srand(time(NULL));

    Location locations[LOCATION_COUNT];
    for (int i = 0; i < LOCATION_COUNT; ++i) {
        locations[i] = generate_location();
        printf("Location %d: %s\n", i + 1, locations[i].city);
        printf("Weather: ");
        print_weather(generate_weather());
        printf("Temperature: %d degrees Celsius\n", locations[i].temperature);
        printf("Rainfall: %d millimeters\n", locations[i].rainfall);
        printf("\n");
    }

    return 0;
}