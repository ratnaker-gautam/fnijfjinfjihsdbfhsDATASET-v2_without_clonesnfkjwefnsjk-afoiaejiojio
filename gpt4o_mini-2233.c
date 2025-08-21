//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_NUM_CITIES 10
#define MAX_STRING_LENGTH 50

typedef struct {
    char name[MAX_STRING_LENGTH];
    float temperature; // in °C
    float humidity;    // in percentage
    float windSpeed;   // in km/h
} CityWeather;

void generateWeather(CityWeather *city) {
    city->temperature = (rand() % 401 - 200) / 10.0; // -20.0 to 20.0
    city->humidity = rand() % 101;                   // 0 to 100%
    city->windSpeed = (rand() % 501) / 10.0;         // 0 to 50.0 km/h
}

void displayWeather(CityWeather *cities, int numCities) {
    printf("\nWeather Simulation Report:\n");
    printf("============================================\n");
    for (int i = 0; i < numCities; i++) {
        printf("City: %s\n", cities[i].name);
        printf("Temperature: %.1f °C\n", cities[i].temperature);
        printf("Humidity: %.1f %%\n", cities[i].humidity);
        printf("Wind Speed: %.1f km/h\n", cities[i].windSpeed);
        printf("--------------------------------------------\n");
    }
}

void initializeCities(CityWeather *cities, int *numCities) {
    *numCities = rand() % MAX_NUM_CITIES + 1; // 1 to 10 cities
    const char *cityNames[] = {
        "Atlantis", "Delphi", "Elysium", "Hades", 
        "Olympus", "Tartarus", "Arcadia", "Xanadu", 
        "Utopia", "Valhalla"
    };

    for (int i = 0; i < *numCities; i++) {
        strncpy(cities[i].name, cityNames[i], MAX_STRING_LENGTH);
        generateWeather(&cities[i]);
    }
}

int main() {
    srand(time(NULL));
    CityWeather cities[MAX_NUM_CITIES];
    int numCities;

    printf("Welcome to the Cryptic Weather Simulation\n");
    printf("============================================\n");
    
    initializeCities(cities, &numCities);
    displayWeather(cities, numCities);

    return 0;
}