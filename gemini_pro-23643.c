//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the time travel range
#define MIN_YEAR 1900
#define MAX_YEAR 2100

// Define the number of time travelers
#define NUM_TRAVELERS 5

// Define the structure of a time traveler
typedef struct {
    int year;
    char *name;
} time_traveler;

// Function to generate a random year within the specified range
int generate_random_year() {
    return MIN_YEAR + rand() % (MAX_YEAR - MIN_YEAR + 1);
}

// Function to generate a random name
char *generate_random_name() {
    static char names[][10] = {"Alice", "Bob", "Carol", "Dave", "Eve"};
    return names[rand() % 5];
}

// Function to create a time traveler with a random year and name
time_traveler create_time_traveler() {
    time_traveler traveler;
    traveler.year = generate_random_year();
    traveler.name = generate_random_name();
    return traveler;
}

// Function to print the time travelers
void print_time_travelers(time_traveler travelers[], int num_travelers) {
    for (int i = 0; i < num_travelers; i++) {
        printf("%s traveled to the year %d\n", travelers[i].name, travelers[i].year);
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of time travelers
    time_traveler travelers[NUM_TRAVELERS];

    // Generate the time travelers
    for (int i = 0; i < NUM_TRAVELERS; i++) {
        travelers[i] = create_time_traveler();
    }

    // Print the time travelers
    print_time_travelers(travelers, NUM_TRAVELERS);

    return 0;
}