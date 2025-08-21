//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30
#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -10

typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY,
    WINDY
} WeatherCondition;

const char* weatherConditionToString(WeatherCondition condition) {
    switch (condition) {
        case SUNNY: return "Sunny";
        case CLOUDY: return "Cloudy";
        case RAINY: return "Rainy";
        case SNOWY: return "Snowy";
        case WINDY: return "Windy";
        default: return "Unknown";
    }
}

int generateRandomTemperature() {
    return rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1) + MIN_TEMPERATURE;
}

WeatherCondition generateRandomWeather() {
    return rand() % 5; // Randomly select a weather condition
}

void simulateWeather() {
    printf("Weather Simulation for the next %d days:\n\n", DAYS);

    // Seed the random number generator
    srand(time(NULL)); 

    for (int day = 1; day <= DAYS; day++) {
        WeatherCondition currentWeather = generateRandomWeather();
        int temperature = generateRandomTemperature();

        printf("Day %d: ", day);
        printf("Weather: %s, ", weatherConditionToString(currentWeather));
        printf("Temperature: %d°C\n", temperature);
        
        switch (currentWeather) {
            case SUNNY:
                printf("It's a bright and sunny day! A perfect time for outdoor activities.\n");
                break;
            case CLOUDY:
                printf("The sky is overcast with clouds, but no rain is expected.\n");
                break;
            case RAINY:
                printf("It's raining! Don't forget your umbrella if you're heading out!\n");
                break;
            case SNOWY:
                printf("Snowflakes are falling gently from the sky. A good day for building a snowman!\n");
                break;
            case WINDY:
                printf("Hold on to your hats! It's quite windy today.\n");
                break;
        }
        printf("----------------------------------------------------\n");
    }
}

int main() {
    simulateWeather();
    return 0;
}