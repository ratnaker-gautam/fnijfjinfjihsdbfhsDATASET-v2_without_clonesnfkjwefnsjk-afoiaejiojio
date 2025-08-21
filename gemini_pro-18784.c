//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of time travelers
#define MAX_TRAVELERS 10

// Define the maximum number of time periods
#define MAX_PERIODS 100

// Define the maximum length of a time period name
#define MAX_PERIOD_NAME 32

// Define the data structure for a time period
typedef struct time_period {
    char name[MAX_PERIOD_NAME];
    int year;
} time_period;

// Define the data structure for a time traveler
typedef struct time_traveler {
    char name[32];
    int year_of_birth;
    int current_year;
    int destination_year;
} time_traveler;

// Define the array of time periods
time_period periods[MAX_PERIODS];

// Define the array of time travelers
time_traveler travelers[MAX_TRAVELERS];

// Define the current year
int current_year;

// Define the destination year
int destination_year;

// Initialize the time periods
void init_periods() {
    strcpy(periods[0].name, "Prehistoric Era");
    periods[0].year = -1000000;
    strcpy(periods[1].name, "Ancient Egypt");
    periods[1].year = -3000;
    strcpy(periods[2].name, "Roman Empire");
    periods[2].year = -1;
    strcpy(periods[3].name, "Middle Ages");
    periods[3].year = 500;
    strcpy(periods[4].name, "Renaissance");
    periods[4].year = 1400;
    strcpy(periods[5].name, "Age of Exploration");
    periods[5].year = 1500;
    strcpy(periods[6].name, "Industrial Revolution");
    periods[6].year = 1750;
    strcpy(periods[7].name, "Victorian Era");
    periods[7].year = 1837;
    strcpy(periods[8].name, "Modern Era");
    periods[8].year = 1900;
    strcpy(periods[9].name, "Future");
    periods[9].year = 2000;
}

// Initialize the time travelers
void init_travelers() {
    strcpy(travelers[0].name, "John Smith");
    travelers[0].year_of_birth = 1950;
    travelers[0].current_year = 2023;
    travelers[0].destination_year = 2050;
    strcpy(travelers[1].name, "Jane Doe");
    travelers[1].year_of_birth = 1960;
    travelers[1].current_year = 2023;
    travelers[1].destination_year = 2075;
    strcpy(travelers[2].name, "Michael Jones");
    travelers[2].year_of_birth = 1970;
    travelers[2].current_year = 2023;
    travelers[2].destination_year = 2100;
    strcpy(travelers[3].name, "Sarah Miller");
    travelers[3].year_of_birth = 1980;
    travelers[3].current_year = 2023;
    travelers[3].destination_year = 2125;
    strcpy(travelers[4].name, "Robert Brown");
    travelers[4].year_of_birth = 1990;
    travelers[4].current_year = 2023;
    travelers[4].destination_year = 2150;
}

// Print the time periods
void print_periods() {
    printf("Time Periods:\n");
    for (int i = 0; i < MAX_PERIODS; i++) {
        printf("%s (%d)\n", periods[i].name, periods[i].year);
    }
}

// Print the time travelers
void print_travelers() {
    printf("Time Travelers:\n");
    for (int i = 0; i < MAX_TRAVELERS; i++) {
        printf("%s (%d to %d)\n", travelers[i].name, travelers[i].year_of_birth, travelers[i].destination_year);
    }
}

// Get the time period index
int get_period_index(int year) {
    for (int i = 0; i < MAX_PERIODS; i++) {
        if (periods[i].year == year) {
            return i;
        }
    }
    return -1;
}

// Get the time traveler index
int get_traveler_index(char *name) {
    for (int i = 0; i < MAX_TRAVELERS; i++) {
        if (strcmp(travelers[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Travel to the past
void travel_to_past(time_traveler *traveler) {
    int period_index = get_period_index(traveler->destination_year);
    if (period_index == -1) {
        printf("Invalid destination year: %d\n", traveler->destination_year);
        return;
    }
    traveler->current_year = traveler->destination_year;
    printf("%s traveled to the past to %s (%d)\n", traveler->name, periods[period_index].name, traveler->destination_year);
}

// Travel to the future
void travel_to_future(time_traveler *traveler) {
    int period_index = get_period_index(traveler->destination_year);
    if (period_index == -1) {
        printf("Invalid destination year: %d\n", traveler->destination_year);
        return;
    }
    traveler->current_year = traveler->destination_year;
    printf("%s traveled to the future to %s (%d)\n", traveler->name, periods[period_index].name, traveler->destination_year);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the time periods
    init_periods();

    // Initialize the time travelers
    init_travelers();

    // Print the time periods
    print_periods();

    // Print the time travelers
    print_travelers();

    // Get the current year
    current_year = 2023;

    // Get the destination year
    destination_year = 2100;

    // Travel to the past
    travel_to_past(&travelers[0]);

    // Travel to the future
    travel_to_future(&travelers[1]);

    return 0;
}