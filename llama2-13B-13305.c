//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WEATHER_TYPES 5
#define MAX_CITIES 10

typedef struct {
    char *name;
    char *description;
    int temperature;
    int humidity;
} weather_data_t;

typedef struct {
    char *name;
    weather_data_t weather[MAX_WEATHER_TYPES];
} city_data_t;

city_data_t cities[MAX_CITIES];

void generate_weather(city_data_t *city) {
    int i;
    for (i = 0; i < MAX_WEATHER_TYPES; i++) {
        city->weather[i].temperature = (rand() % 100) - 50;
        city->weather[i].humidity = (rand() % 100) - 50;
        switch (i) {
            case 0:
                city->weather[i].description = "Sunny";
                break;
            case 1:
                city->weather[i].description = "Cloudy";
                break;
            case 2:
                city->weather[i].description = "Rainy";
                break;
            case 3:
                city->weather[i].description = "Thunderstorm";
                break;
            case 4:
                city->weather[i].description = "Snowy";
                break;
        }
    }
}

void print_weather(city_data_t *city) {
    int i;
    for (i = 0; i < MAX_WEATHER_TYPES; i++) {
        printf("%s: %d%c%d\n", city->weather[i].description, city->weather[i].temperature, (i == 0 || i == 1) ? ' ' : ',', city->weather[i].humidity);
    }
}

int main() {
    int i;
    for (i = 0; i < MAX_CITIES; i++) {
        cities[i].name = "City #";
        generate_weather(&cities[i]);
        print_weather(&cities[i]);
    }
    return 0;
}