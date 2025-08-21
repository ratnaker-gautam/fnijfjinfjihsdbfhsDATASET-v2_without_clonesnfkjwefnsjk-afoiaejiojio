//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_COUNTRY_LENGTH 30
#define MAX_CITIES 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int population;
} City;

typedef struct {
    char name[MAX_COUNTRY_LENGTH];
    City cities[MAX_CITIES];
    int city_count;
} Country;

void add_city(Country *country, const char *city_name, int population) {
    if (country->city_count < MAX_CITIES) {
        strncpy(country->cities[country->city_count].name, city_name, MAX_NAME_LENGTH);
        country->cities[country->city_count].population = population;
        country->city_count++;
    } else {
        printf("Maximum city limit reached for %s.\n", country->name);
    }
}

void display_country_info(const Country *country) {
    printf("Country: %s\n", country->name);
    printf("Cities:\n");
    for (int i = 0; i < country->city_count; i++) {
        printf("\t%s - Population: %d\n", country->cities[i].name, country->cities[i].population);
    }
}

void find_largest_city(const Country *country) {
    if (country->city_count == 0) {
        printf("No cities in %s to evaluate.\n", country->name);
        return;
    }
    City largest_city = country->cities[0];
    for (int i = 1; i < country->city_count; i++) {
        if (country->cities[i].population > largest_city.population) {
            largest_city = country->cities[i];
        }
    }
    printf("Largest city in %s: %s with a population of %d.\n", country->name, largest_city.name, largest_city.population);
}

void free_country(Country *country) {
    memset(country, 0, sizeof(Country));
}

int main() {
    Country *countries = malloc(sizeof(Country) * 3);
    
    if (countries == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    // Initialize countries with dummy data
    strncpy(countries[0].name, "Country A", MAX_COUNTRY_LENGTH);
    countries[0].city_count = 0;    
    add_city(&countries[0], "City A1", 500000);
    add_city(&countries[0], "City A2", 1500000);
    
    strncpy(countries[1].name, "Country B", MAX_COUNTRY_LENGTH);
    countries[1].city_count = 0;    
    add_city(&countries[1], "City B1", 2000000);
    
    strncpy(countries[2].name, "Country C", MAX_COUNTRY_LENGTH);
    countries[2].city_count = 0;    
    add_city(&countries[2], "City C1", 850000);
    add_city(&countries[2], "City C2", 1200000);
    add_city(&countries[2], "City C3", 300000);

    // Display information for each country
    for (int i = 0; i < 3; i++) {
        display_country_info(&countries[i]);
        find_largest_city(&countries[i]);
        printf("\n");
    }

    // Free allocated memory
    for (int i = 0; i < 3; i++) {
        free_country(&countries[i]);
    }
    free(countries);
    
    return EXIT_SUCCESS;
}