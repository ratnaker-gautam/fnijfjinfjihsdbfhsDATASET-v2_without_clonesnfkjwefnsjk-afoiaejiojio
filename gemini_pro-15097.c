//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 1000 // Number of points
#define MAX_TEMP 50.0 // Maximum temperature
#define MIN_TEMP 0.0 // Minimum temperature
#define MAX_RAIN 100.0 // Maximum rainfall
#define MIN_RAIN 0.0 // Minimum rainfall
#define MAX_WIND 100.0 // Maximum wind speed
#define MIN_WIND 0.0 // Minimum wind speed

typedef struct {
    double temp;
    double rain;
    double wind;
} Weather;

// Initialize the weather data
void init_weather(Weather *weather) {
    for (int i = 0; i < N; i++) {
        weather[i].temp = (double)rand() / (double)RAND_MAX * (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
        weather[i].rain = (double)rand() / (double)RAND_MAX * (MAX_RAIN - MIN_RAIN) + MIN_RAIN;
        weather[i].wind = (double)rand() / (double)RAND_MAX * (MAX_WIND - MIN_WIND) + MIN_WIND;
    }
}

// Print the weather data
void print_weather(Weather *weather) {
    for (int i = 0; i < N; i++) {
        printf("Temp: %.2f, Rain: %.2f, Wind: %.2f\n", weather[i].temp, weather[i].rain, weather[i].wind);
    }
}

// Update the weather data
void update_weather(Weather *weather) {
    for (int i = 0; i < N; i++) {
        // Update the temperature
        weather[i].temp += (double)rand() / (double)RAND_MAX * 2.0 - 1.0;
        // Keep the temperature within bounds
        if (weather[i].temp > MAX_TEMP) {
            weather[i].temp = MAX_TEMP;
        } else if (weather[i].temp < MIN_TEMP) {
            weather[i].temp = MIN_TEMP;
        }

        // Update the rainfall
        weather[i].rain += (double)rand() / (double)RAND_MAX * 5.0 - 2.5;
        // Keep the rainfall within bounds
        if (weather[i].rain > MAX_RAIN) {
            weather[i].rain = MAX_RAIN;
        } else if (weather[i].rain < MIN_RAIN) {
            weather[i].rain = MIN_RAIN;
        }

        // Update the wind speed
        weather[i].wind += (double)rand() / (double)RAND_MAX * 10.0 - 5.0;
        // Keep the wind speed within bounds
        if (weather[i].wind > MAX_WIND) {
            weather[i].wind = MAX_WIND;
        } else if (weather[i].wind < MIN_WIND) {
            weather[i].wind = MIN_WIND;
        }
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the weather data
    Weather weather[N];

    // Initialize the weather data
    init_weather(weather);

    // Print the weather data
    print_weather(weather);

    // Update the weather data
    update_weather(weather);

    // Print the updated weather data
    print_weather(weather);

    return 0;
}