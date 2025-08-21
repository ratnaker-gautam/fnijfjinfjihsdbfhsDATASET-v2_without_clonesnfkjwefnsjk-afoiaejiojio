//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30  // Total days to simulate
#define MAX_TEMP 40  // Maximum temperature in Celsius
#define MIN_TEMP -10  // Minimum temperature in Celsius
#define MAX_HUMIDITY 100  // Maximum humidity percentage
#define MIN_HUMIDITY 0  // Minimum humidity percentage

typedef struct {
    int day;
    int temperature;
    int humidity;
    char *condition;
} Weather;

const char *weather_conditions[] = {
    "Sunny",
    "Cloudy",
    "Rainy",
    "Stormy",
    "Snowy",
    "Windy",
    "Foggy"
};

void generate_weather(Weather *weather) {
    weather->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    weather->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    int condition_index = rand() % (sizeof(weather_conditions) / sizeof(weather_conditions[0]));
    weather->condition = (char *)weather_conditions[condition_index];
}

void print_weather(const Weather *weather) {
    printf("Day %02d: Temperature: %d°C, Humidity: %d%%, Condition: %s\n", 
            weather->day, weather->temperature, weather->humidity, weather->condition);
}

void simulate_weather() {
    Weather forecast[DAYS];
    srand(time(NULL));

    for (int i = 0; i < DAYS; i++) {
        forecast[i].day = i + 1;  // Days start from 1
        generate_weather(&forecast[i]);
    }

    printf("30-Day Weather Forecast:\n");
    printf("-------------------------\n");
    for (int i = 0; i < DAYS; i++) {
        print_weather(&forecast[i]);
    }
}

int main() {
    simulate_weather();
    return 0;
}