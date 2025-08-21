//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_CITIES 10

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Date dateOfEstablishment;
    int population;
} City;

typedef struct {
    City cities[MAX_CITIES];
    int cityCount;
} CityManager;

// Function declarations
void initializeCityManager(CityManager *manager);
void addCity(CityManager *manager, char *name, Date date, int population);
void displayCities(CityManager *manager);

int main() {
    CityManager manager;
    initializeCityManager(&manager);

    Date city1Date = {1, 1, 1800};
    addCity(&manager, "New York", city1Date, 8000000);

    Date city2Date = {1, 1, 1700};
    addCity(&manager, "Los Angeles", city2Date, 4000000);

    Date city3Date = {1, 1, 1900};
    addCity(&manager, "Chicago", city3Date, 2700000);

    displayCities(&manager);

    return 0;
}

void initializeCityManager(CityManager *manager) {
    manager->cityCount = 0;
}

void addCity(CityManager *manager, char *name, Date date, int population) {
    if (manager->cityCount < MAX_CITIES) {
        strncpy(manager->cities[manager->cityCount].name, name, MAX_NAME_LENGTH - 1);
        manager->cities[manager->cityCount].name[MAX_NAME_LENGTH - 1] = '\0'; // Ensure null-termination
        manager->cities[manager->cityCount].dateOfEstablishment = date;
        manager->cities[manager->cityCount].population = population;
        manager->cityCount++;
    } else {
        printf("Error: Cannot add more than %d cities.\n", MAX_CITIES);
    }
}

void displayCities(CityManager *manager) {
    printf("\n*** List of Cities ***\n");
    for (int i = 0; i < manager->cityCount; ++i) {
        City city = manager->cities[i];
        printf("City Name: %s\n", city.name);
        printf("Date of Establishment: %02d/%02d/%04d\n", 
               city.dateOfEstablishment.day, 
               city.dateOfEstablishment.month, 
               city.dateOfEstablishment.year);
        printf("Population: %d\n\n", city.population);
    }
}