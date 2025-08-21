//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 30

struct Weather {
    int temperature;
    int precipitation;
    char description[20];
};

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of Weather structs to store the weather data
    struct Weather weather[NUM_DAYS];

    // Generate the weather data
    for (int i = 0; i < NUM_DAYS; i++) {
        // Generate a random temperature between -10 and 40 degrees Celsius
        weather[i].temperature = rand() % 51 - 10;

        // Generate a random precipitation value between 0 and 100%
        weather[i].precipitation = rand() % 101;

        // Generate a random weather description
        switch (rand() % 4) {
            case 0:
                strcpy(weather[i].description, "Clear");
                break;
            case 1:
                strcpy(weather[i].description, "Partly Cloudy");
                break;
            case 2:
                strcpy(weather[i].description, "Cloudy");
                break;
            case 3:
                strcpy(weather[i].description, "Raining");
                break;
        }
    }

    // Print the weather data
    printf("Weather Forecast for the Next %d Days\n", NUM_DAYS);
    printf("---------------------------------------------------\n");
    printf("%-10s%-10s%-10s\n", "Day", "Temperature", "Precipitation");
    for (int i = 0; i < NUM_DAYS; i++) {
        printf("%-10d%-10d%-10s\n", i + 1, weather[i].temperature, weather[i].description);
    }

    return 0;
}