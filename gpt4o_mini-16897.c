//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7
#define MAX_TEMP 40
#define MIN_TEMP -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef struct {
    int day;
    float temperature;
    float humidity;
    char description[30];
} Weather;

const char* descriptions[] = {
    "Sunny", "Cloudy", "Rainy", "Windy", "Stormy", "Snowy", "Foggy"
};

void generateWeather(Weather *weather) {
    for (int i = 0; i < DAYS; i++) {
        weather[i].day = i + 1;
        weather[i].temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP + ((float)(rand() % 100) / 100);
        weather[i].humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;
        weather[i].description[0] = '\0'; // Clear the string

        int descIndex = rand() % (sizeof(descriptions) / sizeof(descriptions[0]));
        snprintf(weather[i].description, sizeof(weather[i].description), "%s", descriptions[descIndex]);
    }
}

void displayWeather(const Weather *weather) {
    printf("Weather Forecast for the Next %d Days:\n", DAYS);
    printf("Day\tTemperature (°C)\tHumidity (%%)\tDescription\n");
    printf("--------------------------------------------------\n");
    
    for (int i = 0; i < DAYS; i++) {
        printf("%d\t%.2f\t\t%.2f\t\t%s\n", weather[i].day, weather[i].temperature, weather[i].humidity, weather[i].description);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator with current time

    Weather forecast[DAYS];
    generateWeather(forecast);
    
    displayWeather(forecast);

    return 0;
}