//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAY_LENGTH 86400  // 24 hours in seconds
#define WEATHER_CHANGE_PROBABILITY 0.3  // probability of weather change per hour
#define MAX_WEATHER_TYPES 5  // maximum number of weather types

typedef struct {
    char name[20];  // weather type name
    int probability;  // probability of this weather type
} weather_type_t;

weather_type_t weather_types[] = {
    {"Sunny", 0.6},
    {"Cloudy", 0.3},
    {"Rainy", 0.1},
    {"Thunderstorm", 0.05},
    {"Snowy", 0.02}
};

int main() {
    srand(time(NULL));  // seed random number generator

    int current_weather = -1;  // current weather type index
    int previous_weather = -1;  // previous weather type index
    int hours_since_last_change = 0;  // hours since last weather change

    printf("Weather Simulation\n");

    while (1) {
        // simulate hours passing
        for (int i = 0; i < 24; i++) {
            hours_since_last_change += 3600;  // simulate 1 hour passing
            if (hours_since_last_change >= DAY_LENGTH) {
                hours_since_last_change = 0;  // reset hours since last change
                // check for weather change
                int next_weather_index = (current_weather + 1) % MAX_WEATHER_TYPES;
                if (next_weather_index != previous_weather) {
                    previous_weather = current_weather;
                    current_weather = next_weather_index;
                    printf("Weather changed to %s\n", weather_types[current_weather].name);
                }
            }
        }

        // print current weather
        printf("Current weather: %s\n", weather_types[current_weather].name);

        // simulate weather changes
        int weather_change_probability = WEATHER_CHANGE_PROBABILITY * (rand() / RAND_MAX);
        if (weather_change_probability > 0.5) {
            current_weather = (current_weather + 1) % MAX_WEATHER_TYPES;
            printf("Weather changed to %s\n", weather_types[current_weather].name);
        }

        // wait for user input
        printf("Press enter to continue...");
        getchar();
    }

    return 0;
}