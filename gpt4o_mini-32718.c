//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_DAYS 30

typedef struct {
    char description[30];
    int temperature;
    int humidity;
    int windSpeed;
} Weather;

void generateWeather(Weather *w) {
    const char *descriptions[] = {
        "Sunny", "Cloudy", "Rainy", "Stormy", "Snowy",
        "Foggy", "Windy", "Misty", "Hot", "Cold"
    };
    
    int index = rand() % 10; // random index for the description
    strcpy(w->description, descriptions[index]);
    w->temperature = (rand() % 41) - 10; // temperature between -10 and 30
    w->humidity = rand() % 101; // humidity between 0 and 100%
    w->windSpeed = rand() % 31; // wind speed between 0 and 30 km/h
}

void printWeather(const Weather *w, int day) {
    printf("Day %d: Weather Condition: %s, Temperature: %d°C, Humidity: %d%%, Wind Speed: %d km/h\n",
           day + 1, w->description, w->temperature, w->humidity, w->windSpeed);
}

void simulateWeather() {
    Weather forecast[MAX_DAYS];
    srand(time(NULL));

    for (int i = 0; i < MAX_DAYS; i++) {
        generateWeather(&forecast[i]);
    }

    printf("30-Day Weather Simulation\n");
    printf("============================\n");
    for (int i = 0; i < MAX_DAYS; i++) {
        printWeather(&forecast[i], i);
    }
}

int main() {
    simulateWeather();
    return 0;
}