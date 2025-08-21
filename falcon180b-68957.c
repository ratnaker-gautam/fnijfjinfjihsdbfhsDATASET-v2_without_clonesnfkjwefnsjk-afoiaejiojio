//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// define the weather types
#define SUNNY 1
#define CLOUDY 2
#define RAINY 3
#define THUNDERSTORM 4

// define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 100

// define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 50

// define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// define the precipitation range
#define MIN_PRECIPITATION 0
#define MAX_PRECIPITATION 100

// define the weather conditions
char* weather_conditions[] = {
    "It is a beautiful day with clear skies.",
    "The sky is covered with clouds, but it's not raining.",
    "The rain is pouring down, and the sky is dark.",
    "There is a thunderstorm, and lightning strikes the ground."
};

int main() {
    srand(time(NULL)); // seed the random number generator with the current time

    // initialize the weather variables
    int weather_type = SUNNY;
    int temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    int wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    int humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    int precipitation = rand() % (MAX_PRECIPITATION - MIN_PRECIPITATION + 1) + MIN_PRECIPITATION;

    printf("Welcome to the medieval weather simulation!\n");
    printf("The current weather is %s.\n", weather_conditions[weather_type]);
    printf("The temperature is %d degrees.\n", temperature);
    printf("The wind speed is %d mph.\n", wind_speed);
    printf("The humidity is %d percent.\n", humidity);
    printf("The precipitation is %d mm.\n", precipitation);

    return 0;
}