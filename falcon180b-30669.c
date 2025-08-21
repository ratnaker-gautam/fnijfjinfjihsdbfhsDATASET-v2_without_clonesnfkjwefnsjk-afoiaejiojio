//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MIN_TEMP -50
#define MAX_TEMP 50

struct City {
    char name[20]; // Name of the city
    int population; // Population of the city
    int temperature; // Current temperature in the city
};

// Function to generate a random number within a range
int rand_in_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to initialize a city with random values
void init_city(struct City* city) {
    strcpy(city->name, "City ");
    city->population = rand_in_range(1000, 10000);
    city->temperature = rand_in_range(MIN_TEMP, MAX_TEMP);
}

// Function to update the temperature of a city
void update_temperature(struct City* city) {
    city->temperature += rand_in_range(-5, 5); // Randomly change the temperature by -5 to 5 degrees
}

// Function to print the details of a city
void print_city(struct City* city) {
    printf("Name: %s\n", city->name);
    printf("Population: %d\n", city->population);
    printf("Temperature: %d\n", city->temperature);
}

int main() {
    srand(time(NULL)); // Seed the random number generator with current time

    struct City cities[MAX_CITIES]; // Array of cities

    // Initialize the cities with random values
    for (int i = 0; i < MAX_CITIES; i++) {
        init_city(&cities[i]);
    }

    // Print the initial state of the cities
    printf("Initial state of cities:\n");
    for (int i = 0; i < MAX_CITIES; i++) {
        print_city(&cities[i]);
    }

    // Simulate weather changes for 10 days
    for (int day = 0; day < 10; day++) {
        printf("\nDay %d:\n", day + 1);

        // Update the temperature of each city
        for (int i = 0; i < MAX_CITIES; i++) {
            update_temperature(&cities[i]);
        }

        // Print the current state of the cities
        for (int i = 0; i < MAX_CITIES; i++) {
            print_city(&cities[i]);
        }
    }

    return 0;
}