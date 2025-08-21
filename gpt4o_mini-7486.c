//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VILLAGES 5
#define MAX_WIND_SPEED 50

typedef enum {
    SUNNY,
    RAINY,
    STORMY,
    FOGGY,
    SNOWY
} WeatherCondition;

typedef struct {
    char name[30];
    WeatherCondition weather;
    int temperature;  // in Fahrenheit
    int windSpeed;    // in miles per hour
} Village;

void generateWeather(Village *village) {
    // Randomly assign a weather condition
    village->weather = rand() % 5;

    // Set temperature based on weather
    switch (village->weather) {
        case SUNNY:
            village->temperature = rand() % 21 + 60; // 60 to 80 F
            village->windSpeed = rand() % MAX_WIND_SPEED;
            break;
        case RAINY:
            village->temperature = rand() % 21 + 50; // 50 to 70 F
            village->windSpeed = rand() % (MAX_WIND_SPEED / 2);
            break;
        case STORMY:
            village->temperature = rand() % 16 + 40; // 40 to 56 F
            village->windSpeed = rand() % (MAX_WIND_SPEED) + 20; // 20 to 69 mph
            break;
        case FOGGY:
            village->temperature = rand() % 21 + 45; // 45 to 65 F
            village->windSpeed = rand() % (MAX_WIND_SPEED / 4);
            break;
        case SNOWY:
            village->temperature = rand() % 21 + 20; // 20 to 40 F
            village->windSpeed = rand() % (MAX_WIND_SPEED / 3);
            break;
    }
}

void printWeatherDescription(Village village) {
    const char *weatherDescriptions[] = {
        "The sun shines brightly upon the land.",
        "Gentle rain falls, nourishing the fields.",
        "A storm rages, with roaring winds and heavy rain.",
        "A thick fog blankets the village, obscuring all view.",
        "Snow falls softly, turning the village into a winter wonderland."
    };

    printf("In the village of %s:\n", village.name);
    printf("%s\n", weatherDescriptions[village.weather]);
    printf("Temperature: %d°F\n", village.temperature);
    printf("Wind Speed: %d mph\n", village.windSpeed);
    printf("==================================================\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Village villages[MAX_VILLAGES] = {
        {"Oakwood", SUNNY, 0, 0},
        {"Riverside", RAINY, 0, 0},
        {"Stonehaven", STORMY, 0, 0},
        {"Fogshire", FOGGY, 0, 0},
        {"Winterfell", SNOWY, 0, 0}
    };

    // Generate weather for each village
    for (int i = 0; i < MAX_VILLAGES; i++) {
        generateWeather(&villages[i]);
    }

    // Display the weather for each village
    for (int i = 0; i < MAX_VILLAGES; i++) {
        printWeatherDescription(villages[i]);
    }

    return 0;
}