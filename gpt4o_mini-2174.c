//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 30
#define NUM_CITIES 5

typedef struct {
    char name[50];
    float temperatures[NUM_DAYS];
    float humidity[NUM_DAYS];
} CityWeather;

void initialize_city_weather(CityWeather *city, const char *name) {
    snprintf(city->name, sizeof(city->name), "%s", name);
    for (int i = 0; i < NUM_DAYS; i++) {
        city->temperatures[i] = (rand() % 4000) / 100.0; // Temp range from 0 to 40.0
        city->humidity[i] = (rand() % 101) / 1.0; // Humidity range from 0 to 100%
    }
}

void display_weather(const CityWeather *city) {
    printf("Weather data for %s:\n", city->name);
    printf("Day\tTemperature (°C)\tHumidity (%%)\n");
    for (int i = 0; i < NUM_DAYS; i++) {
        printf("%d\t%.2f\t\t\t%.2f\n", i + 1, city->temperatures[i], city->humidity[i]);
    }
    printf("\n");
}

void analyze_weather(const CityWeather *city) {
    float total_temp = 0.0, total_humidity = 0.0;
    float max_temp = city->temperatures[0], min_temp = city->temperatures[0];
    
    for (int i = 0; i < NUM_DAYS; i++) {
        total_temp += city->temperatures[i];
        total_humidity += city->humidity[i];

        if (city->temperatures[i] > max_temp) {
            max_temp = city->temperatures[i];
        }
        if (city->temperatures[i] < min_temp) {
            min_temp = city->temperatures[i];
        }
    }

    float avg_temp = total_temp / NUM_DAYS;
    float avg_humidity = total_humidity / NUM_DAYS;

    printf("Weather summary for %s:\n", city->name);
    printf("Average Temperature: %.2f°C\n", avg_temp);
    printf("Max Temperature: %.2f°C\n", max_temp);
    printf("Min Temperature: %.2f°C\n", min_temp);
    printf("Average Humidity: %.2f%%\n\n", avg_humidity);
}

int main() {
    srand(time(NULL));

    CityWeather cities[NUM_CITIES] = {
        { "New York" },
        { "Los Angeles" },
        { "Chicago" },
        { "Houston" },
        { "Phoenix" }
    };

    for (int i = 0; i < NUM_CITIES; i++) {
        initialize_city_weather(&cities[i], cities[i].name);
        display_weather(&cities[i]);
        analyze_weather(&cities[i]);
    }

    return 0;
}