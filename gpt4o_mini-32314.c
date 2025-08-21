//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define weather types
#define SUNNY 0
#define RAINY 1
#define CLOUDY 2
#define SNOWY 3

const char *weather_conditions[] = {
    "Sunny with a chance of unicorns",
    "Rainy - bring out your rubber duck!",
    "Cloudy with a chance of meatballs",
    "Snowy - perfect for snowmen and snowball fights!"
};

void get_weather_update(int *temperature, int *weather_condition) {
    *temperature = rand() % 101 - 30; // Temperature between -30 and 70
    *weather_condition = rand() % 4;   // Random weather condition
}

void display_weather(int temperature, int weather_condition) {
    printf("Current temperature: %d°C\n", temperature);
    printf("Weather update: %s\n", weather_conditions[weather_condition]);
}

void initiate_weather_forecast() {
    printf("Weather Forecasting Service Activated!\n");
    printf("Expect the unexpected and prepare your umbrellas...\n\n");
}

int main() {
    srand(time(NULL));
    
    int temperature;
    int weather_condition;

    initiate_weather_forecast();

    // Weather simulation loop
    for (int day = 1; day <= 7; day++) {
        printf("Day %d Weather Report:\n", day);
        get_weather_update(&temperature, &weather_condition);
        display_weather(temperature, weather_condition);
        printf("\n");
        
        if (weather_condition == RAINY) {
            printf("Warning! You might find yourself looking like a wet dog!\n");
        } else if (weather_condition == SNOWY) {
            printf("Remember to wear your mittens, or your fingers might freeze off!\n");
        } else if (weather_condition == CLOUDY) {
            printf("A perfect day for a nap, or three! Enjoy!\n");
        } else if (weather_condition == SUNNY) {
            printf("Don't forget your sunglasses unless you want to squint like a bewildered lemur!\n");
        }
        
        printf("--------------------------------------------------\n");
        // A small comedic delay to simulate thinking time
        for (int wait = 0; wait < 3; wait++) {
            printf("Waiting for weather data... %d...\n", wait + 1);
            sleep(1); // let's simulate that we're thinking about the weather!
        }
        printf("\n");
    }

    printf("Thank you for using the Weather Forecasting Service!\n");
    printf("May your days be weathered with cheer and a side of sunblock!\n");

    return 0;
}