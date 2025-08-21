//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of years to travel
#define MAX_YEARS 100

// Define the minimum year we can travel to
#define MIN_YEAR 1900

// Define the maximum year we can travel to
#define MAX_YEAR 2100

// Function to get a random year within the specified range
int get_random_year(int min_year, int max_year) {
    return (rand() % (max_year - min_year + 1)) + min_year;
}

// Function to simulate time travel
void time_travel(int year) {
    // Print a message indicating that we have traveled to the specified year
    printf("You have traveled to the year %d!\n", year);

    // Generate a random event that could happen in the specified year
    int event = rand() % 5;
    switch (event) {
        case 0:
            printf("You meet a famous historical figure.\n");
            break;
        case 1:
            printf("You witness a major historical event.\n");
            break;
        case 2:
            printf("You experience a technological marvel of the time.\n");
            break;
        case 3:
            printf("You learn about a forgotten piece of history.\n");
            break;
        case 4:
            printf("You have a life-changing experience.\n");
            break;
    }

    // Print a message indicating that the time travel experience is over
    printf("Your time travel experience is now over.\n");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Get a random year to travel to
    int year = get_random_year(MIN_YEAR, MAX_YEAR);

    // Simulate time travel to the specified year
    time_travel(year);

    return 0;
}