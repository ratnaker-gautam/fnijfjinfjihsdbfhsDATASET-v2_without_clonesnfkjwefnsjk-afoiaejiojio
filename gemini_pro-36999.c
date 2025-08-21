//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather constants
#define SUNNY          1
#define CLOUDY         2
#define RAINY          3
#define SNOWY          4

// Temperature constants
#define MIN_TEMP        0
#define MAX_TEMP        100

// Wind speed constants
#define CALM           0
#define BREEZY         1
#define WINDY          2
#define STORMY         3

// Global variables
int weather;
int temperature;
int wind_speed;

// Function prototypes
void generate_weather();
void generate_temperature();
void generate_wind_speed();
void print_weather();

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the weather, temperature, and wind speed
    generate_weather();
    generate_temperature();
    generate_wind_speed();

    // Print the weather
    print_weather();

    return 0;
}

void generate_weather() {
    // Generate a random number between 1 and 4
    weather = rand() % 4 + 1;
}

void generate_temperature() {
    // Generate a random number between MIN_TEMP and MAX_TEMP
    temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
}

void generate_wind_speed() {
    // Generate a random number between 0 and 3
    wind_speed = rand() % 4;
}

void print_weather() {
    // Print the weather, temperature, and wind speed
    printf("The weather is ");
    switch (weather) {
        case SUNNY:
            printf("sunny");
            break;
        case CLOUDY:
            printf("cloudy");
            break;
        case RAINY:
            printf("rainy");
            break;
        case SNOWY:
            printf("snowy");
            break;
    }
    printf(".\n");

    printf("The temperature is %d degrees Fahrenheit.\n", temperature);

    printf("The wind speed is ");
    switch (wind_speed) {
        case CALM:
            printf("calm");
            break;
        case BREEZY:
            printf("breezy");
            break;
        case WINDY:
            printf("windy");
            break;
        case STORMY:
            printf("stormy");
            break;
    }
    printf(".\n");
}