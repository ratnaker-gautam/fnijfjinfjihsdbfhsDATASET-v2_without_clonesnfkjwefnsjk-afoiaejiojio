//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 10

typedef struct {
    int day;
    char* weather_condition;
    float temperature;
} Weather;

void generate_weather(Weather* w, int day) {
    // Array of weather conditions for random selection
    const char* conditions[] = {
        "Sunny",
        "Cloudy",
        "Rainy",
        "Snowy",
        "Windy",
        "Foggy",
        "Stormy"
    };

    // Generate a random temperature between -10 and 35 degrees Celsius
    w->temperature = (rand() % 46) - 10; // From -10 to 35
    w->day = day;

    // Randomly select a weather condition
    int condition_index = rand() % (sizeof(conditions) / sizeof(conditions[0]));
    w->weather_condition = (char*)conditions[condition_index];
}

void simulate_weather(int days) {
    Weather weather_forecast[DAYS];

    printf("Weather Simulation for Next %d Days:\n", days);
    printf("-------------------------------------------------\n");

    for(int i = 0; i < days; i++) {
        generate_weather(&weather_forecast[i], i + 1);
        printf("Day %d: %s, Temperature: %.1f°C\n",
               weather_forecast[i].day,
               weather_forecast[i].weather_condition,
               weather_forecast[i].temperature);
    }

    printf("-------------------------------------------------\n");
    printf("Weather simulation complete. Enjoy your day!\n");
}

int main() {
    // Seed the random number generator for unique outcomes
    srand(time(NULL));

    // Simulate the weather for a defined number of days
    simulate_weather(DAYS);

    return 0;
}