//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 30
#define MIN_TEMP 0

// Define the number of weather conditions
#define NUM_WEATHER 5

// Define the weather conditions
static char weather[NUM_WEATHER][5] = {
    "Sunny",
    "Cloudy",
    "Rainy",
    "Thunderstorm",
    "Snowy"
};

// Define the probability of each weather condition
static int prob[NUM_WEATHER] = {
    0.3, 0.2, 0.25, 0.15, 0.1
};

// Define the temperature range
static int min_temp, max_temp;

void init_weather(void) {
    // Generate a random temperature range
    min_temp = rand() % (MIN_TEMP - 1) + 1;
    max_temp = rand() % (MAX_TEMP - 1) + 1;
}

void simulate_weather(void) {
    // Generate a random weather condition
    int weather_index = rand() % NUM_WEATHER;

    // Calculate the temperature based on the weather condition
    int temp = (weather_index == 0) ? min_temp : (weather_index == 4) ? max_temp : (min_temp + (weather_index * (max_temp - min_temp) / NUM_WEATHER));

    // Print the weather and temperature
    printf("The weather today is %s and the temperature is %d degrees Celsius.\n", weather[weather_index], temp);
}

int main(void) {
    init_weather();

    for (int i = 0; i < 10; i++) {
        simulate_weather();
    }

    return 0;
}