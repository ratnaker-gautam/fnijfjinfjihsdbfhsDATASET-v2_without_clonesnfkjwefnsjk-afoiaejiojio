//Code Llama-13B DATASET v1.0 Category: Weather simulation ; Style: post-apocalyptic
// weather_simulation.c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Weather data structure
struct weather {
    char* city;
    char* weather_condition;
    int temperature;
};

// Weather simulation function
void weather_simulation(int num_days, struct weather* weather_data) {
    // Initialize random seed
    srand(time(NULL));

    // Loop for each day
    for (int i = 0; i < num_days; i++) {
        // Generate random temperature
        int temperature = rand() % 50 - 25;

        // Generate random weather condition
        char* weather_condition = "sunny";
        if (temperature < -10) {
            weather_condition = "snowy";
        } else if (temperature < 0) {
            weather_condition = "cloudy";
        } else if (temperature > 15) {
            weather_condition = "hot";
        }

        // Print weather data
        printf("%s: %s, temperature: %d\n", weather_data[i].city, weather_condition, temperature);
    }
}

// Main function
int main() {
    // Initialize weather data array
    struct weather weather_data[5] = {
        {"New York", "sunny", 25},
        {"London", "cloudy", 15},
        {"Tokyo", "hot", 30},
        {"Moscow", "snowy", -10},
        {"Beijing", "sunny", 20}
    };

    // Simulate weather for 5 days
    weather_simulation(5, weather_data);

    return 0;
}