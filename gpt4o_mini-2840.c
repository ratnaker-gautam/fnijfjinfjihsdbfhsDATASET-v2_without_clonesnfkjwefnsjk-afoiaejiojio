//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather structure to hold weather data
typedef struct {
    char condition[20];
    float temperature;
    float humidity;
} Weather;

// Function prototypes
void generateWeather(Weather *w);
void displayWeather(const Weather *w);
void simulateWeatherChanges(Weather *currentWeather);

int main() {
    srand(time(NULL)); // Seed for random generator

    Weather currentWeather;
    generateWeather(&currentWeather);
    
    printf("Initial Weather State:\n");
    displayWeather(&currentWeather);

    // Simulate weather changes for 5 iterations
    for (int i = 0; i < 5; i++) {
        printf("\nSimulating weather change %d...\n", i + 1);
        simulateWeatherChanges(&currentWeather);
        displayWeather(&currentWeather);
    }

    return 0;
}

// Function to generate random weather
void generateWeather(Weather *w) {
    const char *conditions[] = {"Sunny", "Rainy", "Cloudy", "Stormy", "Snowy"};
    strcpy(w->condition, conditions[rand() % 5]);
    w->temperature = (rand() % 40) - 10; // Temperature between -10C to +30C
    w->humidity = rand() % 101; // Humidity between 0% to 100%
}

// Function to display current weather
void displayWeather(const Weather *w) {
    printf("Weather Condition: %s\n", w->condition);
    printf("Temperature: %.1f°C\n", w->temperature);
    printf("Humidity: %.1f%%\n", w->humidity);
}

// Function to simulate weather changes
void simulateWeatherChanges(Weather *currentWeather) {
    // Randomly change the weather condition
    const char *conditions[] = {"Sunny", "Rainy", "Cloudy", "Stormy", "Snowy"};
    strcpy(currentWeather->condition, conditions[rand() % 5]);
    
    // Randomly adjust the temperature and humidity
    currentWeather->temperature += (rand() % 11) - 5; // Change temperature by -5 to +5
    currentWeather->humidity += (rand() % 21) - 10; // Change humidity by -10% to +10%

    // Keep temperature within realistic bounds
    if (currentWeather->temperature < -10) currentWeather->temperature = -10;
    if (currentWeather->temperature > 30) currentWeather->temperature = 30;

    // Keep humidity within realistic bounds
    if (currentWeather->humidity < 0) currentWeather->humidity = 0;
    if (currentWeather->humidity > 100) currentWeather->humidity = 100;
}