//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 30
#define NUM_CITIES 5

// Enum for weather conditions
typedef enum {
    CLEAR,
    CLOUDY,
    RAINY,
    SNOWY,
    WINDY,
    STORMY
} WeatherCondition;

// Structure to hold weather data for a city
typedef struct {
    char name[30];
    WeatherCondition conditions[NUM_DAYS];
    float temperatures[NUM_DAYS];
    float humidity[NUM_DAYS];
} CityWeather;

// Function to get a random weather condition
WeatherCondition get_random_weather() {
    return rand() % 6; // 0 to 5 for the enum
}

// Function to generate random temperature
float generate_temperature(WeatherCondition condition) {
    switch (condition) {
        case CLEAR: return (rand() % 20) + 20.0; // 20 to 39 degrees
        case CLOUDY: return (rand() % 15) + 15.0; // 15 to 30 degrees
        case RAINY: return (rand() % 10) + 10.0; // 10 to 19 degrees
        case SNOWY: return (rand() % 10) - 5.0; // -5 to 4 degrees
        case WINDY: return (rand() % 15) + 10.0; // 10 to 24 degrees
        case STORMY: return (rand() % 5) + 10.0; // 10 to 14 degrees
    }
    return 0.0; // Default value (should not reach here)
}

// Function to generate random humidity
float generate_humidity(WeatherCondition condition) {
    switch (condition) {
        case CLEAR: return (rand() % 20) + 30.0; // 30% to 50%
        case CLOUDY: return (rand() % 30) + 50.0; // 50% to 80%
        case RAINY: return (rand() % 40) + 60.0; // 60% to 100%
        case SNOWY: return (rand() % 10) + 70.0; // 70% to 80%
        case WINDY: return (rand() % 30); // 0% to 30%
        case STORMY: return (rand() % 20) + 80.0; // 80% to 100%
    }
    return 0.0; // Default value (should not reach here)
}

// Function to simulate weather data for a city
void simulate_weather(CityWeather *city) {
    for (int day = 0; day < NUM_DAYS; day++) {
        city->conditions[day] = get_random_weather();
        city->temperatures[day] = generate_temperature(city->conditions[day]);
        city->humidity[day] = generate_humidity(city->conditions[day]);
    }
}

// Function to print weather data for a city
void print_weather(const CityWeather *city) {
    printf("Weather data for %s:\n", city->name);
    printf("Day\tCondition\tTemperature\tHumidity\n");
    for (int day = 0; day < NUM_DAYS; day++) {
        const char *condition_names[] = {"Clear", "Cloudy", "Rainy", "Snowy", "Windy", "Stormy"};
        printf("%d\t%s\t\t%.2f°C\t\t%.2f%%\n", day + 1, condition_names[city->conditions[day]], 
               city->temperatures[day], city->humidity[day]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    CityWeather cities[NUM_CITIES] = {
        {"City A"},
        {"City B"},
        {"City C"},
        {"City D"},
        {"City E"}
    };

    // Simulate weather for each city
    for (int i = 0; i < NUM_CITIES; i++) {
        simulate_weather(&cities[i]);
    }

    // Print weather for each city
    for (int i = 0; i < NUM_CITIES; i++) {
        print_weather(&cities[i]);
    }

    return 0;
}