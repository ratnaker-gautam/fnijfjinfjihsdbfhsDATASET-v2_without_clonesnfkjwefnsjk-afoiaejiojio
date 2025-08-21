//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather data structure
typedef struct {
    float temperature;
    float humidity;
    float wind_speed;
    float precipitation;
} weather_t;

// Weather simulation function
void simulate_weather(weather_t *weather) {
    // Update temperature
    weather->temperature += (rand() % 10 - 5) / 10.0;
    if (weather->temperature < -20.0) {
        weather->temperature = -20.0;
    } else if (weather->temperature > 40.0) {
        weather->temperature = 40.0;
    }

    // Update humidity
    weather->humidity += (rand() % 10 - 5) / 100.0;
    if (weather->humidity < 0.0) {
        weather->humidity = 0.0;
    } else if (weather->humidity > 1.0) {
        weather->humidity = 1.0;
    }

    // Update wind speed
    weather->wind_speed += (rand() % 10 - 5) / 10.0;
    if (weather->wind_speed < 0.0) {
        weather->wind_speed = 0.0;
    } else if (weather->wind_speed > 100.0) {
        weather->wind_speed = 100.0;
    }

    // Update precipitation
    weather->precipitation += (rand() % 10 - 5) / 100.0;
    if (weather->precipitation < 0.0) {
        weather->precipitation = 0.0;
    } else if (weather->precipitation > 1.0) {
        weather->precipitation = 1.0;
    }
}

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Initialize weather data
    weather_t weather = {
        .temperature = 20.0,
        .humidity = 0.5,
        .wind_speed = 10.0,
        .precipitation = 0.0
    };

    // Simulate weather for 100 days
    for (int day = 1; day <= 100; day++) {
        printf("Day %d:\n", day);
        printf("Temperature: %.1f degrees Celsius\n", weather.temperature);
        printf("Humidity: %.1f%%\n", weather.humidity * 100.0);
        printf("Wind speed: %.1f km/h\n", weather.wind_speed);
        printf("Precipitation: %.1f mm\n", weather.precipitation * 100.0);

        // Update weather
        simulate_weather(&weather);
    }

    return 0;
}