//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7
#define TEMP_MIN -10
#define TEMP_MAX 35
#define PRECIPITATION_PROBABILITY 50  // in percent

typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY,
    WINDY
} WeatherType;

typedef struct {
    int temperature;
    WeatherType weather;
} DailyWeather;

const char* weatherToString(WeatherType weather) {
    switch (weather) {
        case SUNNY: return "Sunny";
        case CLOUDY: return "Cloudy";
        case RAINY: return "Rainy";
        case SNOWY: return "Snowy";
        case WINDY: return "Windy";
        default: return "Unknown";
    }
}

WeatherType generateWeather() {
    int weatherChance = rand() % 100;
    if (weatherChance < 20) {
        return SUNNY;
    } else if (weatherChance < 40) {
        return CLOUDY;
    } else if (weatherChance < PRECIPITATION_PROBABILITY) {
        return RAINY;
    } else if (weatherChance < (PRECIPITATION_PROBABILITY + 10)) {
        return SNOWY;
    } else {
        return WINDY;
    }
}

int generateTemperature() {
    return (rand() % (TEMP_MAX - TEMP_MIN + 1)) + TEMP_MIN;
}

void displayWeather(DailyWeather weekWeather[DAYS]) {
    printf("Weekly Weather Forecast:\n");
    printf("--------------------------\n");
    for (int i = 0; i < DAYS; i++) {
        printf("Day %d: %s, Temperature: %d°C\n", i + 1, weatherToString(weekWeather[i].weather), weekWeather[i].temperature);
    }
    printf("--------------------------\n");
}

void simulateWeather(DailyWeather weekWeather[DAYS]) {
    for (int i = 0; i < DAYS; i++) {
        weekWeather[i].weather = generateWeather();
        weekWeather[i].temperature = generateTemperature();
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    
    DailyWeather weekWeather[DAYS];
    
    simulateWeather(weekWeather);
    displayWeather(weekWeather);

    printf("Remember to take an umbrella if it's rainy, and enjoy the sunshine!\n");

    return 0;
}