//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CLOUDY 0
#define SUNNY 1
#define RAINY 2
#define SNOWY 3
#define TORNADO 4

const char* weather_conditions[] = {
    "It's as cloudy as a moody teenager's mind.",
    "The sun is shining! Grab your sunglasses unless you're a vampire.",
    "Rain! Perfect for thinking about your life choices or washing your car.. again.",
    "Snow's falling, so take your sled and channel your inner child… or just a hot cocoa.",
    "Tornado warning! Please do not attempt to outrun it. Spoiler: you won’t."
};

void generate_random_weather(int *weather, int *temperature) {
    *weather = rand() % 5; // Generates random weather condition between 0 and 4
    *temperature = (rand() % 61) - 20; // Generates random temperature between -20 and 40
}

void simulate_weather(int weather, int temperature) {
    printf("Weather Simulation Report:\n\n");
    
    switch (weather) {
        case CLOUDY:
            printf("%s\n", weather_conditions[CLOUDY]);
            if (temperature < 0) {
                printf("And it's freezing! Better keep that moody teenager inside!\n");
            }
            break;
        case SUNNY:
            printf("%s\n", weather_conditions[SUNNY]);
            if (temperature > 30) {
                printf("Are you sure you’re not frying an egg on the sidewalk?\n");
            }
            break;
        case RAINY:
            printf("%s\n", weather_conditions[RAINY]);
            if (temperature < 10) {
                printf("If you’re out, wear a raincoat and consider questioning your life decisions!\n");
            }
            break;
        case SNOWY:
            printf("%s\n", weather_conditions[SNOWY]);
            if (temperature < -10) {
                printf("If you're outside, you're either very brave or very lost!\n");
            }
            break;
        case TORNADO:
            printf("%s\n", weather_conditions[TORNADO]);
            printf("Run, Forrest, run! Unless you're a storm chaser. Then go get your camera!\n");
            break;
    }
    
    printf("Current temperature: %d°C\n\n", temperature);
}

int main() {
    srand(time(0)); // Seed for randomness
    int weather, temperature;

    for (int i = 0; i < 5; i++) {
        printf("Generating weather forecast #%d...\n", i + 1);
        generate_random_weather(&weather, &temperature);
        simulate_weather(weather, temperature);
        printf("-----\n");
    }

    printf("Thank you for reading the weather simulation! Now go outside... or not!\n");
    return 0;
}