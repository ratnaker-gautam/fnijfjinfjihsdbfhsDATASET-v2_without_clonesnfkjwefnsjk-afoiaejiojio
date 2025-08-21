//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Define the maximum number of time travelers
#define MAX_TRAVELERS 10

// Define the maximum number of years a traveler can travel
#define MAX_YEARS 100

// Define the minimum year a traveler can travel to
#define MIN_YEAR 1900

// Define the maximum year a traveler can travel to
#define MAX_YEAR 2100

// Struct to represent a time traveler
typedef struct {
    int year;
    char name[50];
} Traveler;

// Function to generate a random year within the specified range
int generateRandomYear(int minYear, int maxYear) {
    return (rand() % (maxYear - minYear + 1)) + minYear;
}

// Function to generate a random name
void generateRandomName(char *name) {
    int length = rand() % 10 + 5; // Generate a random name length between 5 and 15 characters
    for (int i = 0; i < length; i++) {
        name[i] = (rand() % 26) + 'a'; // Generate a random lowercase letter
    }
    name[length] = '\0'; // Null-terminate the string
}

// Function to create a new time traveler
Traveler createTraveler() {
    Traveler traveler;
    traveler.year = generateRandomYear(MIN_YEAR, MAX_YEAR);
    generateRandomName(traveler.name);
    return traveler;
}

// Function to simulate time travel
void simulateTimeTravel(Traveler *travelers, int numTravelers) {
    // Loop through each traveler
    for (int i = 0; i < numTravelers; i++) {
        // Print the traveler's name and destination year
        printf("Time traveler %s traveled to the year %d.\n", travelers[i].name, travelers[i].year);
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of time travelers
    Traveler travelers[MAX_TRAVELERS];

    // Generate a random number of travelers between 1 and MAX_TRAVELERS
    int numTravelers = rand() % MAX_TRAVELERS + 1;

    // Create the time travelers
    for (int i = 0; i < numTravelers; i++) {
        travelers[i] = createTraveler();
    }

    // Simulate time travel
    simulateTimeTravel(travelers, numTravelers);

    return 0;
}