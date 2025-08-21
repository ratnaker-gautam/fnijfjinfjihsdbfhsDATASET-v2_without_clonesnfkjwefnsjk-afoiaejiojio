//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CITY_NAME_LENGTH 100
#define MAX_NUM_CITIES 100

typedef struct {
    char name[MAX_CITY_NAME_LENGTH];
    double temperature;
    char unit[10];
} City;

int numCities = 0;
City cities[MAX_NUM_CITIES];

void addCity(char* name, double temperature, char* unit) {
    if (numCities >= MAX_NUM_CITIES) {
        printf("Error: Maximum number of cities reached\n");
        return;
    }

    strcpy(cities[numCities].name, name);
    cities[numCities].temperature = temperature;
    strcpy(cities[numCities].unit, unit);

    numCities++;
}

void displayCities() {
    printf("Cities:\n");
    for (int i = 0; i < numCities; i++) {
        printf("%s - %.2f %s\n", cities[i].name, cities[i].temperature, cities[i].unit);
    }
}

void convertTemperature(int cityIndex, char* targetUnit) {
    if (cityIndex < 0 || cityIndex >= numCities) {
        printf("Error: City not found\n");
        return;
    }

    double temperature = cities[cityIndex].temperature;
    char sourceUnit[10] = {0};
    strcpy(sourceUnit, cities[cityIndex].unit);

    if (strcmp(sourceUnit, "C") == 0) {
        if (strcmp(targetUnit, "F") == 0) {
            temperature = (temperature * 9.0 / 5.0) + 32;
        } else if (strcmp(targetUnit, "K") == 0) {
            temperature += 273.15;
        } else {
            printf("Error: Invalid target unit\n");
            return;
        }
    } else if (strcmp(sourceUnit, "F") == 0) {
        if (strcmp(targetUnit, "C") == 0) {
            temperature = (temperature - 32) * 5.0 / 9.0;
        } else if (strcmp(targetUnit, "K") == 0) {
            temperature = (temperature + 459.67) * 5.0 / 9.0;
        } else {
            printf("Error: Invalid target unit\n");
            return;
        }
    } else if (strcmp(sourceUnit, "K") == 0) {
        if (strcmp(targetUnit, "C") == 0) {
            temperature = temperature - 273.15;
        } else if (strcmp(targetUnit, "F") == 0) {
            temperature = (temperature * 9.0 / 5.0) - 459.67;
        } else {
            printf("Error: Invalid target unit\n");
            return;
        }
    } else {
        printf("Error: Invalid source unit\n");
        return;
    }

    printf("Converted temperature: %.2f %s\n", temperature, targetUnit);
}

int main() {
    addCity("New York", 20.5, "C");
    addCity("Los Angeles", 68.0, "F");
    addCity("London", 15.0, "C");

    displayCities();

    convertTemperature(0, "F");
    convertTemperature(1, "C");
    convertTemperature(2, "K");

    return 0;
}