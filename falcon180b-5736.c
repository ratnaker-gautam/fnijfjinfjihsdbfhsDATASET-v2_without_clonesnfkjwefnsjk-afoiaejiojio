//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define global variables
int temperature;
int humidity;
int wind_speed;
int cloud_cover;
int precipitation;
int weather_condition;

// Define weather conditions
#define SUNNY 1
#define PARTLY_CLOUDY 2
#define CLOUDY 3
#define RAINY 4
#define SNOWY 5

// Define function prototypes
void generate_weather_conditions();
void update_weather();
void print_weather();

int main() {
    srand(time(NULL));
    generate_weather_conditions();
    while(1) {
        update_weather();
        print_weather();
        sleep(5);
    }
    return 0;
}

void generate_weather_conditions() {
    temperature = rand() % 101;
    humidity = rand() % 101;
    wind_speed = rand() % 101;
    cloud_cover = rand() % 101;
    precipitation = rand() % 101;
    weather_condition = rand() % 5;
}

void update_weather() {
    // Update weather conditions based on current weather
    if(weather_condition == SUNNY) {
        temperature += 5;
        humidity -= 5;
        wind_speed += 5;
        cloud_cover -= 5;
        precipitation = 0;
    }
    else if(weather_condition == PARTLY_CLOUDY) {
        temperature += 3;
        humidity -= 2;
        wind_speed += 3;
        cloud_cover -= 2;
        precipitation = 0;
    }
    else if(weather_condition == CLOUDY) {
        temperature -= 3;
        humidity += 2;
        wind_speed -= 3;
        cloud_cover += 2;
        precipitation = 0;
    }
    else if(weather_condition == RAINY) {
        temperature -= 5;
        humidity += 5;
        wind_speed -= 5;
        cloud_cover += 5;
        precipitation = 50;
    }
    else if(weather_condition == SNOWY) {
        temperature -= 10;
        humidity += 10;
        wind_speed -= 10;
        cloud_cover += 10;
        precipitation = 100;
    }
}

void print_weather() {
    printf("Current weather conditions:\n");
    printf("Temperature: %d\n", temperature);
    printf("Humidity: %d\n", humidity);
    printf("Wind speed: %d\n", wind_speed);
    printf("Cloud cover: %d\n", cloud_cover);
    printf("Precipitation: %d\n", precipitation);
}