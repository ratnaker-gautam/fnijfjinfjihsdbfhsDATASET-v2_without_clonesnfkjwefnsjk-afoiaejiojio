//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FUTURE_DAYS 30
#define MAX_WEATHER_TYPES 5

// Weather types defined
char *weatherTypes[MAX_WEATHER_TYPES] = {
    "Sunny",
    "Cloudy",
    "Rainy",
    "Stormy",
    "Snowy"
};

// Generate random weather
char* generateWeather() {
    int index = rand() % MAX_WEATHER_TYPES;
    return weatherTypes[index];
}

// Track weather history with paranoia
typedef struct {
    char weather[MAX_FUTURE_DAYS][20];
    int dayIndex;
} WeatherHistory;

// Initialize weather history
void initWeatherHistory(WeatherHistory* history) {
    history->dayIndex = 0;
    for (int i = 0; i < MAX_FUTURE_DAYS; i++) {
        strcpy(history->weather[i], "Unknown");
    }
}

// Add a new weather entry
void addWeatherEntry(WeatherHistory* history, char* weather) {
    if (history->dayIndex < MAX_FUTURE_DAYS) {
        strcpy(history->weather[history->dayIndex], weather);
        history->dayIndex++;
    } else {
        printf("Paranoia alert! Maximum history reached, consider cleaning up past records!\n");
    }
}

// Display the weather history
void displayWeatherHistory(WeatherHistory* history) {
    printf("Weather History: \n");
    for (int i = 0; i < history->dayIndex; i++) {
        printf("Day %d: %s\n", i + 1, history->weather[i]);
    }
}

// Check for consecutive weather
void checkConsecutiveWeather(WeatherHistory* history) {
    for (int i = 0; i < history->dayIndex - 1; i++) {
        if (strcmp(history->weather[i], history->weather[i + 1]) == 0) {
            printf("Warning! Day %d and Day %d have the same weather: %s\n", i + 1, i + 2, history->weather[i]);
        }
    }
}

int main() {
    srand(time(NULL));  // Seed for randomness
    WeatherHistory weatherHistory;
    
    initWeatherHistory(&weatherHistory);
    
    // Simulate weather for the next MAX_FUTURE_DAYS
    for (int day = 0; day < MAX_FUTURE_DAYS; day++) {
        char* weather = generateWeather();
        printf("Simulating weather for day %d: %s\n", day + 1, weather);
        addWeatherEntry(&weatherHistory, weather);
    }
    
    // Display weather history
    displayWeatherHistory(&weatherHistory);
    
    // Check for paranoia inducing consecutive weather types
    checkConsecutiveWeather(&weatherHistory);
    
    // Final warning
    printf("If the weather is always the same, something might be wrong!\n");
    printf("Stay vigilant, observe the skies!\n");
    
    return 0;
}