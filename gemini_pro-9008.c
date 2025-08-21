//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a struct to store a conspiracy theory
typedef struct {
    char *name;
    char *description;
    int popularity;
} conspiracy_theory;

// Define an array of conspiracy theories
conspiracy_theory theories[] = {
    {"Flat Earth", "The Earth is flat, not round.", 10},
    {"Moon Landing Hoax", "The moon landing was faked by the government.", 20},
    {"9/11 Inside Job", "The 9/11 attacks were orchestrated by the government.", 30},
    {"JFK Assassination Conspiracy", "John F. Kennedy was assassinated by a conspiracy of government officials.", 40},
    {"Area 51 Aliens", "Area 51 is a secret military base where the government studies aliens.", 50},
    {"Illuminati", "The Illuminati is a secret society that controls the world.", 60},
    {"New World Order", "The New World Order is a plan by the global elite to establish a one-world government.", 70},
    {"Chemtrails", "Chemtrails are secretly sprayed by the government to control the population.", 80},
    {"Fluoride in Water", "Fluoride is added to water by the government to make people more docile.", 90},
    {"GMOs Are Evil", "Genetically modified organisms (GMOs) are a threat to human health.", 100}
};

// Define the number of conspiracy theories
#define NUM_THEORIES 10

// Generate a random conspiracy theory
conspiracy_theory generate_conspiracy_theory() {
    // Get a random number between 0 and NUM_THEORIES - 1
    int random_index = rand() % NUM_THEORIES;

    // Return the conspiracy theory at the random index
    return theories[random_index];
}

// Print a conspiracy theory
void print_conspiracy_theory(conspiracy_theory theory) {
    // Print the name of the conspiracy theory
    printf("Name: %s\n", theory.name);

    // Print the description of the conspiracy theory
    printf("Description: %s\n", theory.description);

    // Print the popularity of the conspiracy theory
    printf("Popularity: %d\n", theory.popularity);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate 10 random conspiracy theories
    for (int i = 0; i < 10; i++) {
        // Generate a random conspiracy theory
        conspiracy_theory theory = generate_conspiracy_theory();

        // Print the conspiracy theory
        print_conspiracy_theory(theory);

        printf("\n");
    }

    return 0;
}