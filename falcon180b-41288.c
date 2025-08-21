//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define MAX_WEATHER_TYPES 4

struct City {
    char name[50];
    int temperature;
    int humidity;
    int wind_speed;
    int weather_type;
};

void generate_random_weather(struct City* city) {
    city->temperature = rand() % 101;
    city->humidity = rand() % 101;
    city->wind_speed = rand() % 101;
    city->weather_type = rand() % MAX_WEATHER_TYPES;
}

void print_weather(struct City* city) {
    printf("City: %s\n", city->name);
    printf("Temperature: %d degrees\n", city->temperature);
    printf("Humidity: %d%%\n", city->humidity);
    printf("Wind Speed: %d mph\n", city->wind_speed);
    printf("Weather Type: ");
    switch(city->weather_type) {
        case 0:
            printf("Sunny\n");
            break;
        case 1:
            printf("Rainy\n");
            break;
        case 2:
            printf("Cloudy\n");
            break;
        case 3:
            printf("Stormy\n");
            break;
    }
}

int main() {
    srand(time(0));
    struct City cities[MAX_CITIES];
    for(int i = 0; i < MAX_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i+1);
        generate_random_weather(&cities[i]);
    }
    for(int i = 0; i < MAX_CITIES; i++) {
        print_weather(&cities[i]);
    }
    return 0;
}