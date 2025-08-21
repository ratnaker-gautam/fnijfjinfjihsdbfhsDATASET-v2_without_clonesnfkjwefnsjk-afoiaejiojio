//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 10

typedef struct {
    float temperature; // in Celsius
    float humidity;    // in percentage
    char description[30];
} Weather;

void generate_weather(Weather *w) {
    w->temperature = (rand() % 401 - 200) / 10.0;  // generates temperature between -20 to 20
    w->humidity = rand() % 101;                    // generates humidity between 0% to 100%

    int weather_condition = rand() % 4; // four different weather conditions
    switch (weather_condition) {
        case 0:
            snprintf(w->description, sizeof(w->description), "Sunny");
            break;
        case 1:
            snprintf(w->description, sizeof(w->description), "Cloudy");
            break;
        case 2:
            snprintf(w->description, sizeof(w->description), "Rainy");
            break;
        case 3:
            snprintf(w->description, sizeof(w->description), "Stormy");
            break;
        default:
            snprintf(w->description, sizeof(w->description), "Unknown");
            break;
    }
}

void print_weather(const Weather *w, int day) {
    printf("Day %d: Temperature: %.1f°C, Humidity: %.1f%%, Condition: %s\n",
           day + 1, w->temperature, w->humidity, w->description);
}

int main() {
    Weather forecast[DAYS];
    srand(time(NULL)); // Seed for random number generation

    printf("Weather Simulation for the next %d days:\n", DAYS);
    printf("---------------------------------------------------------\n");

    for (int i = 0; i < DAYS; i++) {
        generate_weather(&forecast[i]);
        print_weather(&forecast[i], i);
    }

    printf("---------------------------------------------------------\n");
    return 0;
}