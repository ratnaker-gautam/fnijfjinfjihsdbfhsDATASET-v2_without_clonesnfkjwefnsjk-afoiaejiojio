//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 5
#define DAYS 7

typedef struct {
    char name[30];
    float temperature[DAYS]; // Array to store temperature for 7 days
    float humidity[DAYS];     // Array to store humidity for 7 days
    float windSpeed[DAYS];    // Array to store wind speed for 7 days
} City;

void generateWeatherData(City* city) {
    for (int i = 0; i < DAYS; i++) {
        city->temperature[i] = (rand() % 351) / 10.0; // Random temp between 0.0 to 35.0°C
        city->humidity[i] = (rand() % 101) / 1.0;      // Random humidity between 0 to 100%
        city->windSpeed[i] = (rand() % 151) / 10.0;    // Random wind speed between 0.0 to 15.0 m/s
    }
}

void displayWeatherData(City* city) {
    printf("Weather data for %s:\n", city->name);
    printf("%-10s %-10s %-10s %-10s\n", "Day", "Temp (C)", "Humidity (%)", "Wind (m/s)");
    for (int i = 0; i < DAYS; i++) {
        printf("%-10d %-10.1f %-10.1f %-10.1f\n", i + 1, city->temperature[i], city->humidity[i], city->windSpeed[i]);
    }
    printf("\n");
}

void initCities(City cities[], int cityCount) {
    const char* cityNames[] = {"CityA", "CityB", "CityC", "CityD", "CityE"};
    
    for (int i = 0; i < cityCount; i++) {
        snprintf(cities[i].name, sizeof(cities[i].name), "%s", cityNames[i]);
        generateWeatherData(&cities[i]);
    }
}

void findHottestCity(City cities[], int cityCount) {
    float hottestTemperature = -1.0;
    char hottestCity[30];

    for (int i = 0; i < cityCount; i++) {
        for (int j = 0; j < DAYS; j++) {
            if (cities[i].temperature[j] > hottestTemperature) {
                hottestTemperature = cities[i].temperature[j];
                snprintf(hottestCity, sizeof(hottestCity), "%s", cities[i].name);
            }
        }
    }
    
    printf("The hottest city for the week is %s with a temperature of %.1f°C\n", hottestCity, hottestTemperature);
}

void findCoolestCity(City cities[], int cityCount) {
    float coolestTemperature = 100.0;  // Assume a max temperature at start
    char coolestCity[30];

    for (int i = 0; i < cityCount; i++) {
        for (int j = 0; j < DAYS; j++) {
            if (cities[i].temperature[j] < coolestTemperature) {
                coolestTemperature = cities[i].temperature[j];
                snprintf(coolestCity, sizeof(coolestCity), "%s", cities[i].name);
            }
        }
    }
    
    printf("The coolest city for the week is %s with a temperature of %.1f°C\n", coolestCity, coolestTemperature);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    
    City cities[MAX_CITIES];
    
    initCities(cities, MAX_CITIES);
    
    for (int i = 0; i < MAX_CITIES; i++) {
        displayWeatherData(&cities[i]);
    }
    
    findHottestCity(cities, MAX_CITIES);
    findCoolestCity(cities, MAX_CITIES);
    
    return 0;
}