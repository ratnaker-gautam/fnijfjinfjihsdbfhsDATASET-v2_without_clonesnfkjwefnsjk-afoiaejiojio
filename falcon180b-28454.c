//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5
#define NUM_DAYS 7

// Structure for a city
typedef struct {
    char name[20];
    int temperature[NUM_DAYS];
} City;

// Function prototypes
void generateRandomTemperatures(City* city);
void printCityTemperatures(City* city);

int main() {
    City cities[NUM_CITIES];

    // Generate random temperatures for each city
    for (int i = 0; i < NUM_CITIES; i++) {
        generateRandomTemperatures(&cities[i]);
    }

    // Print the temperatures for each city
    for (int i = 0; i < NUM_CITIES; i++) {
        printf("Temperatures for %s:\n", cities[i].name);
        printCityTemperatures(&cities[i]);
    }

    return 0;
}

void generateRandomTemperatures(City* city) {
    srand(time(NULL));

    for (int i = 0; i < NUM_DAYS; i++) {
        city->temperature[i] = rand() % 101;
    }
}

void printCityTemperatures(City* city) {
    printf("Day 1: %d\n", city->temperature[0]);
    printf("Day 2: %d\n", city->temperature[1]);
    printf("Day 3: %d\n", city->temperature[2]);
    printf("Day 4: %d\n", city->temperature[3]);
    printf("Day 5: %d\n", city->temperature[4]);
    printf("Day 6: %d\n", city->temperature[5]);
    printf("Day 7: %d\n", city->temperature[6]);
}