//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WEATHER_TYPES 4
#define DAY_LENGTH 24
#define WEATHER_CHANCES 5

typedef struct {
    char type; // weather type (sunny, cloudy, rainy, etc.)
    int chance; // chance of this weather (0-100)
} weather_t;

weather_t weather[WEATHER_TYPES][WEATHER_CHANCES];
int current_weather = 0; // current weather index
int current_chance = 0; // current weather chance

void simulate_weather(void) {
    // simulate weather conditions for one day
    for (int i = 0; i < DAY_LENGTH; i++) {
        // generate a random weather event
        int weather_event = rand() % WEATHER_TYPES;
        int weather_chance = rand() % 100;

        // update current weather and chance
        if (weather_event == 0) {
            current_weather = 0; // sunny
        } else if (weather_event == 1) {
            current_weather = 1; // cloudy
        } else if (weather_event == 2) {
            current_weather = 2; // rainy
        } else {
            current_weather = 3; // snowy
        }
        current_chance = weather_chance;

        // print current weather and chance
        printf("It's %c outside with a %d%% chance of %s.\n",
            current_weather == 0 ? 'S' : current_weather == 1 ? 'C' : current_weather == 2 ? 'R' : 'S',
            current_chance,
            current_weather == 0 ? "sun" : current_weather == 1 ? "clouds" : current_weather == 2 ? "rain" : "snow"
        );
    }
}

int main(void) {
    // initialize weather data
    for (int i = 0; i < WEATHER_TYPES; i++) {
        for (int j = 0; j < WEATHER_CHANCES; j++) {
            weather[i][j].type = i;
            weather[i][j].chance = j;
        }
    }

    // run weather simulation
    simulate_weather();

    return 0;
}