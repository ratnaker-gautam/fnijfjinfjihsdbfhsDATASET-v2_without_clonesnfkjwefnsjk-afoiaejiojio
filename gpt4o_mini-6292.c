//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CITIES 100
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    int population;
    int resources; // Represents available resources
} City;

typedef struct {
    City cities[MAX_CITIES];
    int count;
} CityList;

void initCityList(CityList *list) {
    list->count = 0; // No cities initially
}

void addCity(CityList *list, const char *name, int population, int resources) {
    if (list->count < MAX_CITIES) {
        strncpy(list->cities[list->count].name, name, NAME_LENGTH - 1);
        list->cities[list->count].name[NAME_LENGTH - 1] = '\0'; // Null-terminate
        list->cities[list->count].population = population;
        list->cities[list->count].resources = resources;
        list->count++;
    } else {
        printf("Error: Maximum cities reached. Can't add more.\n");
    }
}

int binarySearchCity(CityList *list, const char *name) {
    int left = 0;
    int right = list->count - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(list->cities[mid].name, name);

        if (cmp == 0) {
            return mid; // City found
        }
        else if (cmp < 0) {
            left = mid + 1; // Search in right half
        } else {
            right = mid - 1; // Search in left half
        }
    }
    return -1; // City not found
}

void printCity(City city) {
    printf("City Name: %s\n", city.name);
    printf("Population: %d\n", city.population);
    printf("Resources: %d\n", city.resources);
}

void sortCities(CityList *list) {
    for (int i = 0; i < list->count - 1; i++) {
        for (int j = 0; j < list->count - i - 1; j++) {
            if (strcmp(list->cities[j].name, list->cities[j + 1].name) > 0) {
                // Swap cities
                City temp = list->cities[j];
                list->cities[j] = list->cities[j + 1];
                list->cities[j + 1] = temp;
            }
        }
    }
}

void displayCities(CityList *list) {
    printf("Survivor Cities:\n");
    for (int i = 0; i < list->count; i++) {
        printCity(list->cities[i]);
    }
}

int main() {
    CityList cities;
    initCityList(&cities);

    // In a world ravaged by war and despair, supplies and safe havens are scarce.
    addCity(&cities, "Gloomhaven", 3000, 500);
    addCity(&cities, "Wastelandia", 1500, 200);
    addCity(&cities, "Fortitude", 5000, 800);
    addCity(&cities, "Doom City", 1000, 300);
    addCity(&cities, "Hopeville", 4500, 700);

    printf("Before sorting:\n");
    displayCities(&cities);

    // Sort the cities alphabetically for efficient searching
    sortCities(&cities);

    printf("\nAfter sorting:\n");
    displayCities(&cities);

    // Searching for a specific city
    char searchCity[NAME_LENGTH];
    printf("\nEnter the name of the city to search for: ");
    fgets(searchCity, sizeof(searchCity), stdin);
    searchCity[strcspn(searchCity, "\n")] = 0; // Remove the newline character

    int index = binarySearchCity(&cities, searchCity);
    if (index != -1) {
        printf("\nCity found!\n");
        printCity(cities.cities[index]);
    } else {
        printf("\nCity not found. Keep searching, survivor!\n");
    }

    return 0;
}