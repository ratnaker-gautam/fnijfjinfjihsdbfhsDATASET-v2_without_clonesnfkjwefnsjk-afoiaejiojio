//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of time travelers
#define MAX_TIME_TRAVELERS 10

// Define the maximum number of years that a time traveler can travel
#define MAX_YEARS_TO_TRAVEL 100

// Define the minimum age that a time traveler can be
#define MIN_AGE_TO_TRAVEL 18

// Define the maximum age that a time traveler can be
#define MAX_AGE_TO_TRAVEL 100

// Define the probability of a time traveler successfully returning from their journey
#define PROBABILITY_OF_SUCCESSFUL_RETURN 0.5

// Define the structure of a time traveler
typedef struct {
    int age;
    int year_of_birth;
    int year_of_travel;
    int year_of_return;
    int successful_return;
} time_traveler;

// Create an array of time travelers
time_traveler time_travelers[MAX_TIME_TRAVELERS];

// Initialize the random number generator
void init_random() {
    srand(time(NULL));
}

// Generate a random age for a time traveler
int generate_age() {
    return rand() % (MAX_AGE_TO_TRAVEL - MIN_AGE_TO_TRAVEL + 1) + MIN_AGE_TO_TRAVEL;
}

// Generate a random year of birth for a time traveler
int generate_year_of_birth() {
    return rand() % 2023 + 1;
}

// Generate a random year of travel for a time traveler
int generate_year_of_travel() {
    return rand() % (2023 + MAX_YEARS_TO_TRAVEL) + 1;
}

// Generate a random year of return for a time traveler
int generate_year_of_return() {
    return rand() % (2023 + MAX_YEARS_TO_TRAVEL) + 1;
}

// Generate a random successful return for a time traveler
int generate_successful_return() {
    return rand() < PROBABILITY_OF_SUCCESSFUL_RETURN * RAND_MAX;
}

// Create a new time traveler
time_traveler create_time_traveler() {
    time_traveler time_traveler;
    time_traveler.age = generate_age();
    time_traveler.year_of_birth = generate_year_of_birth();
    time_traveler.year_of_travel = generate_year_of_travel();
    time_traveler.year_of_return = generate_year_of_return();
    time_traveler.successful_return = generate_successful_return();
    return time_traveler;
}

// Print the information about a time traveler
void print_time_traveler(time_traveler time_traveler) {
    printf("Age: %d\n", time_traveler.age);
    printf("Year of birth: %d\n", time_traveler.year_of_birth);
    printf("Year of travel: %d\n", time_traveler.year_of_travel);
    printf("Year of return: %d\n", time_traveler.year_of_return);
    printf("Successful return: %d\n", time_traveler.successful_return);
}

// Simulate time travel for a group of time travelers
void simulate_time_travel() {
    // Initialize the random number generator
    init_random();

    // Create an array of time travelers
    for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
        time_travelers[i] = create_time_traveler();
    }

    // Print the information about each time traveler
    for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
        print_time_traveler(time_travelers[i]);
    }
}

// Main function
int main() {
    // Simulate time travel
    simulate_time_travel();

    return 0;
}