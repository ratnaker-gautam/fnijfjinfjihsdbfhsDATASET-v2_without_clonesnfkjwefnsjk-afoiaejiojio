//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: secure
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of time travelers.
#define MAX_TRAVELERS 10

// Define the maximum number of time periods.
#define MAX_PERIODS 10

// Define the structure of a time traveler.
typedef struct {
    char name[32];
    int age;
    int year_of_birth;
    int year_of_travel;
} time_traveler;

// Define the structure of a time period.
typedef struct {
    char name[32];
    int year;
    int population;
} time_period;

// Create an array of time travelers.
time_traveler travelers[MAX_TRAVELERS];

// Create an array of time periods.
time_period periods[MAX_PERIODS];

// Initialize the time traveler array.
void init_travelers() {
    for (int i = 0; i < MAX_TRAVELERS; i++) {
        strcpy(travelers[i].name, "Unknown");
        travelers[i].age = 0;
        travelers[i].year_of_birth = 0;
        travelers[i].year_of_travel = 0;
    }
}

// Initialize the time period array.
void init_periods() {
    for (int i = 0; i < MAX_PERIODS; i++) {
        strcpy(periods[i].name, "Unknown");
        periods[i].year = 0;
        periods[i].population = 0;
    }
}

// Get the current time.
time_t get_current_time() {
    time_t current_time;
    time(&current_time);
    return current_time;
}

// Get the time traveler's age.
int get_traveler_age(time_traveler traveler) {
    return get_current_time() - traveler.year_of_birth;
}

// Get the time period's population.
int get_period_population(time_period period) {
    return period.population;
}

// Add a new time traveler.
void add_traveler(char *name, int age, int year_of_birth, int year_of_travel) {
    for (int i = 0; i < MAX_TRAVELERS; i++) {
        if (strcmp(travelers[i].name, "Unknown") == 0) {
            strcpy(travelers[i].name, name);
            travelers[i].age = age;
            travelers[i].year_of_birth = year_of_birth;
            travelers[i].year_of_travel = year_of_travel;
            break;
        }
    }
}

// Add a new time period.
void add_period(char *name, int year, int population) {
    for (int i = 0; i < MAX_PERIODS; i++) {
        if (strcmp(periods[i].name, "Unknown") == 0) {
            strcpy(periods[i].name, name);
            periods[i].year = year;
            periods[i].population = population;
            break;
        }
    }
}

// Print the time traveler array.
void print_travelers() {
    for (int i = 0; i < MAX_TRAVELERS; i++) {
        printf("Name: %s\n", travelers[i].name);
        printf("Age: %d\n", get_traveler_age(travelers[i]));
        printf("Year of birth: %d\n", travelers[i].year_of_birth);
        printf("Year of travel: %d\n\n", travelers[i].year_of_travel);
    }
}

// Print the time period array.
void print_periods() {
    for (int i = 0; i < MAX_PERIODS; i++) {
        printf("Name: %s\n", periods[i].name);
        printf("Year: %d\n", periods[i].year);
        printf("Population: %d\n\n", get_period_population(periods[i]));
    }
}

// Main function.
int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Initialize the time traveler and time period arrays.
    init_travelers();
    init_periods();

    // Add some sample time travelers.
    add_traveler("John Smith", 25, 1990, 2020);
    add_traveler("Jane Doe", 30, 1985, 2025);
    add_traveler("Michael Jones", 35, 1980, 2030);

    // Add some sample time periods.
    add_period("Ancient Egypt", -3000, 1000000);
    add_period("Roman Empire", 0, 5000000);
    add_period("Middle Ages", 1000, 10000000);
    add_period("Renaissance", 1400, 15000000);
    add_period("Industrial Revolution", 1750, 20000000);
    add_period("Modern Era", 1900, 30000000);

    // Print the time traveler array.
    printf("Time Travelers:\n");
    print_travelers();

    // Print the time period array.
    printf("Time Periods:\n");
    print_periods();

    return 0;
}