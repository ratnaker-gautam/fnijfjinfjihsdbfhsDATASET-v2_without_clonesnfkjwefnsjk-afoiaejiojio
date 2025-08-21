//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100

// City structure definition
typedef struct {
    char name[50];
    int temperature;
    int humidity;
    int windSpeed;
} City;

// Function declarations
void generateRandomWeather(City* city);
void printCityWeather(const City* city);
void simulateWeather(City cities[], int numCities, int numDays);

int main() {
    srand(time(NULL));

    // Initialize cities array
    City cities[MAX_CITIES];
    int numCities = 0;

    // Add cities
    cities[numCities++] = (City) {"London", 15, 60, 10};
    cities[numCities++] = (City) {"Paris", 20, 70, 5};
    cities[numCities++] = (City) {"New York", 25, 80, 15};

    // Simulate weather for 7 days
    simulateWeather(cities, numCities, 7);

    return 0;
}

void generateRandomWeather(City* city) {
    city->temperature = rand() % 41 + 1;
    city->humidity = rand() % 101;
    city->windSpeed = rand() % 31 + 1;
}

void printCityWeather(const City* city) {
    printf("City: %s\n", city->name);
    printf("Temperature: %d degrees Celsius\n", city->temperature);
    printf("Humidity: %d%%\n", city->humidity);
    printf("Wind Speed: %d km/h\n\n", city->windSpeed);
}

void simulateWeather(City cities[], int numCities, int numDays) {
    for (int i = 0; i < numCities; i++) {
        printf("Initial weather in %s:\n", cities[i].name);
        printCityWeather(&cities[i]);
    }

    for (int day = 1; day <= numDays; day++) {
        printf("\nDay %d:\n", day);
        for (int i = 0; i < numCities; i++) {
            printf("Weather update for %s:\n", cities[i].name);
            generateRandomWeather(&cities[i]);
            printCityWeather(&cities[i]);
        }
    }
}