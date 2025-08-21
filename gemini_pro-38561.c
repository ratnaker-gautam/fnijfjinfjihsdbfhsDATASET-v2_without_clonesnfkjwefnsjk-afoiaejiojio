//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    double temperature;
    double humidity;
    double wind_speed;
    char *description;
} Weather;

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a weather struct
    Weather weather;

    // Set the initial weather conditions
    weather.temperature = 20.0;
    weather.humidity = 50.0;
    weather.wind_speed = 10.0;
    weather.description = "Partly cloudy";

    // Simulate the weather for 10 days
    for (int i = 0; i < 10; i++) {
        // Update the temperature
        weather.temperature += (double)(rand() % 10 - 5) / 10.0;

        // Update the humidity
        weather.humidity += (double)(rand() % 10 - 5) / 10.0;

        // Update the wind speed
        weather.wind_speed += (double)(rand() % 10 - 5) / 10.0;

        // Update the description
        switch (rand() % 4) {
            case 0:
                weather.description = "Sunny";
                break;
            case 1:
                weather.description = "Partly cloudy";
                break;
            case 2:
                weather.description = "Cloudy";
                break;
            case 3:
                weather.description = "Rainy";
                break;
        }

        // Print the weather forecast
        printf("Day %d:\n", i + 1);
        printf("Temperature: %.1f degrees Celsius\n", weather.temperature);
        printf("Humidity: %.1f%%\n", weather.humidity);
        printf("Wind speed: %.1f m/s\n", weather.wind_speed);
        printf("Description: %s\n\n", weather.description);
    }

    return 0;
}