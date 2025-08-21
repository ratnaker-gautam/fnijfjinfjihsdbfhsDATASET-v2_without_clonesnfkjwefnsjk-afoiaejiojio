//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
} weather_condition;

// Define the temperature range
#define MIN_TEMP 10
#define MAX_TEMP 30

// Define the humidity range
#define MIN_HUMIDITY 30
#define MAX_HUMIDITY 80

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 10

// Define the probability of each weather condition
#define SUNNY_PROB 0.3
#define CLOUDY_PROB 0.4
#define RAINY_PROB 0.2
#define STORMY_PROB 0.1

// Generate a random weather condition
weather_condition get_random_weather() {
    double r = (double)rand() / RAND_MAX;
    if (r < SUNNY_PROB) {
        return SUNNY;
    } else if (r < SUNNY_PROB + CLOUDY_PROB) {
        return CLOUDY;
    } else if (r < SUNNY_PROB + CLOUDY_PROB + RAINY_PROB) {
        return RAINY;
    } else {
        return STORMY;
    }
}

// Generate a random temperature
int get_random_temp() {
    return MIN_TEMP + (rand() % (MAX_TEMP - MIN_TEMP + 1));
}

// Generate a random humidity
int get_random_humidity() {
    return MIN_HUMIDITY + (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1));
}

// Generate a random wind speed
int get_random_wind_speed() {
    return MIN_WIND_SPEED + (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1));
}

// Print the weather report
void print_weather_report(weather_condition w, int t, int h, int ws) {
    char *weather_strings[] = {"Sunny", "Cloudy", "Rainy", "Stormy"};
    printf("The weather is %s.\n", weather_strings[w]);
    printf("The temperature is %d degrees Celsius.\n", t);
    printf("The humidity is %d percent.\n", h);
    printf("The wind speed is %d kilometers per hour.\n", ws);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the weather report
    weather_condition w = get_random_weather();
    int t = get_random_temp();
    int h = get_random_humidity();
    int ws = get_random_wind_speed();
    print_weather_report(w, t, h, ws);

    return 0;
}