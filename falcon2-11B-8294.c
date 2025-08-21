//Falcon2-11B DATASET v1.0 Category: Weather simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7
#define DAYS_IN_MONTH 30
#define TEMPERATURE_MAX 30
#define TEMPERATURE_MIN -10
#define RAIN_CHANCE 50
#define SUN_CHANCE 80

typedef struct {
    char day_of_week[DAYS_IN_WEEK];
    int temperature;
    int rain;
    int sun;
} WeatherData;

int main() {
    srand(time(NULL));

    WeatherData weather[DAYS_IN_MONTH];
    int i;

    // Initialize weather data for the first day
    weather[0].day_of_week[0] = 'M';
    weather[0].temperature = rand() % (TEMPERATURE_MAX - TEMPERATURE_MIN) + TEMPERATURE_MIN;
    weather[0].rain = rand() % 100 < RAIN_CHANCE;
    weather[0].sun = rand() % 100 < SUN_CHANCE;

    // Simulate weather for the rest of the month
    for (i = 1; i < DAYS_IN_MONTH; i++) {
        // Get the index of the previous day
        int prev_day_index = (i - 1) % DAYS_IN_WEEK;

        // Calculate the new temperature based on the previous day's temperature
        weather[i].temperature = weather[prev_day_index].temperature - (rand() % 10 + 1);

        // Calculate the new rain and sun chance based on the previous day's values
        weather[i].rain = weather[prev_day_index].rain + (rand() % 2 == 1);
        weather[i].sun = weather[prev_day_index].sun + (rand() % 2 == 1);
    }

    // Print the weather data for the next 10 days
    for (i = 0; i < DAYS_IN_WEEK; i++) {
        printf("%s - Temperature: %d, Rain: %d, Sun: %d\n",
               weather[i].day_of_week,
               weather[i].temperature,
               weather[i].rain,
               weather[i].sun);
    }

    return 0;
}