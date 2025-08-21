//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5
#define MAX_TEMP 30
#define MIN_TEMP 10

// Structure to hold weather data
typedef struct {
    int temperature;    // Current temperature
    char weather[20];  // Weather condition (e.g. "sunny", "rainy", etc.)
} weather_data_t;

// Function to generate a random weather condition
void generate_weather(weather_data_t *data) {
    int i = rand() % WEATHER_TYPES;
    switch (i) {
        case 0:
            sprintf(data->weather, "Sunny");
            data->temperature = rand() % (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
            break;
        case 1:
            sprintf(data->weather, "Cloudy");
            data->temperature = (rand() % (MAX_TEMP - MIN_TEMP)) + MIN_TEMP;
            break;
        case 2:
            sprintf(data->weather, "Rainy");
            data->temperature = (rand() % (MAX_TEMP - MIN_TEMP)) + MIN_TEMP;
            break;
        case 3:
            sprintf(data->weather, "Snowy");
            data->temperature = (rand() % (MAX_TEMP - MIN_TEMP)) + MIN_TEMP;
            break;
        case 4:
            sprintf(data->weather, "Thundery");
            data->temperature = (rand() % (MAX_TEMP - MIN_TEMP)) + MIN_TEMP;
            break;
        default:
            sprintf(data->weather, "Unknown");
            data->temperature = 0;
            break;
    }
}

int main() {
    weather_data_t data;
    int count = 0;

    // Loop to simulate weather for 10 days
    for (int i = 0; i < 10; i++) {
        generate_weather(&data);
        printf("Day %d: Temperature is %d degrees %s\n", i + 1, data.temperature, data.weather);
        count++;
    }

    printf("Weather Simulation Results:\n");
    printf("Total days with sun: %d\n", count);

    return 0;
}