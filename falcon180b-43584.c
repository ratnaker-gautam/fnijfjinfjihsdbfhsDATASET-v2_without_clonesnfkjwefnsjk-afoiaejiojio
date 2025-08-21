//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 20
#define RAINDROPS 50
#define SNOWFLAKES 100

// Function prototypes
void print_weather(char *weather);
void simulate_weather(int rain_chance, int snow_chance);
void print_weather_conditions(int temperature, char *weather);

int main() {
    srand(time(NULL));
    int temperature = rand() % 30 + 1;
    int rain_chance = rand() % 100;
    int snow_chance = rand() % 100;

    printf("Current weather conditions:\n");
    printf("Temperature: %d degrees Celsius\n", temperature);
    simulate_weather(rain_chance, snow_chance);

    return 0;
}

// Prints the weather
void print_weather(char *weather) {
    if (strcmp(weather, "rain") == 0) {
        printf("It's raining.\n");
    } else if (strcmp(weather, "snow") == 0) {
        printf("It's snowing.\n");
    } else {
        printf("The weather is clear.\n");
    }
}

// Simulates the weather
void simulate_weather(int rain_chance, int snow_chance) {
    if (rain_chance >= 75) {
        printf("It's raining.\n");
    } else if (snow_chance >= 75) {
        printf("It's snowing.\n");
    } else {
        printf("The weather is clear.\n");
    }
}

// Prints the weather conditions
void print_weather_conditions(int temperature, char *weather) {
    printf("Current weather conditions:\n");
    printf("Temperature: %d degrees Celsius\n", temperature);
    printf("Weather: %s\n", weather);
}