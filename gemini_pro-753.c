//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to hold our conspiracy theory data
typedef struct {
    char *title;
    int year;
    char *description;
} ConspiracyTheory;

// Define an array of conspiracy theories
ConspiracyTheory theories[] = {
    {"The Illuminati", 1776, "A secret society that controls the world"},
    {"The Bilderberg Group", 1954, "A group of powerful people who meet in secret to discuss world events"},
    {"The Trilateral Commission", 1973, "A group of wealthy and powerful people who are said to control the global economy"},
    {"The New World Order", 1991, "A plan to create a one-world government"},
    {"The Reptilians", 1998, "A race of shape-shifting aliens who control the world"}
};

// Define the number of theories in the array
int num_theories = sizeof(theories) / sizeof(ConspiracyTheory);

// Generate a random conspiracy theory
ConspiracyTheory generate_conspiracy_theory() {
    // Get a random number between 0 and num_theories - 1
    int random_number = rand() % num_theories;

    // Return the conspiracy theory at the random index
    return theories[random_number];
}

// Print a conspiracy theory
void print_conspiracy_theory(ConspiracyTheory theory) {
    printf("Title: %s\n", theory.title);
    printf("Year: %d\n", theory.year);
    printf("Description: %s\n\n", theory.description);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate 10 random conspiracy theories
    for (int i = 0; i < 10; i++) {
        ConspiracyTheory theory = generate_conspiracy_theory();
        print_conspiracy_theory(theory);
    }

    return 0;
}