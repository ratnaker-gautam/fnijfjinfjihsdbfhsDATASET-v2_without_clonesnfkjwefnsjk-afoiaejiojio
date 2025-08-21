//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7
#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef struct {
    int temperature; // in degrees Celsius
    int humidity;    // in percentage
    char weather[20]; // Weather condition
} Weather;

const char *weather_conditions[] = {"Sunny", "Cloudy", "Rainy", "Stormy", "Snowy"};

void generate_random_weather(Weather *day_weather) {
    day_weather->temperature = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1) + MIN_TEMPERATURE;
    day_weather->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1);
  
    // Randomly select a weather condition
    int condition_index = rand() % (sizeof(weather_conditions) / sizeof(weather_conditions[0]));
    snprintf(day_weather->weather, sizeof(day_weather->weather), "%s", weather_conditions[condition_index]);
}

void print_weather_report(Weather week_weather[], int days) {
    printf("Weekly Weather Report\n");
    printf("=====================\n");
    for (int i = 0; i < days; i++) {
        printf("Day %d: %s\n", i + 1, week_weather[i].weather);
        printf("Temperature: %d°C\n", week_weather[i].temperature);
        printf("Humidity: %d%%\n", week_weather[i].humidity);
        printf("------------------------------------\n");
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    Weather week_weather[DAYS];

    for (int i = 0; i < DAYS; i++) {
        generate_random_weather(&week_weather[i]);
    }

    print_weather_report(week_weather, DAYS);
    
    return 0;
}