//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a struct to represent a conspiracy theory
typedef struct {
    char *name;
    char *description;
    char *evidence;
} ConspiracyTheory;

// Define an array of conspiracy theories
ConspiracyTheory theories[] = {
    {"9/11 was an inside job", "The 9/11 attacks were orchestrated by the US government to justify a war on terror.", "The collapse of the World Trade Center towers was too symmetrical to have been caused by the impact of the planes."},
    {"The moon landing was faked", "The Apollo moon landing was faked by the US government to win the space race.", "No stars are visible in the Apollo 11 photographs."},
    {"JFK was assassinated by a conspiracy", "The assassination of John F. Kennedy was carried out by a conspiracy of high-level government officials.", "The Zapruder film shows that there were multiple shooters."},
    {"Climate change is a hoax", "Climate change is a hoax perpetrated by the Chinese government to weaken the US economy.", "The data on climate change is unreliable."},
    {"The world is controlled by a secret cabal", "The world is secretly controlled by a cabal of wealthy and powerful individuals.", "The Bilderberg Group is a meeting of the world's elite to discuss and coordinate their plans."}
};

// Generate a random conspiracy theory
ConspiracyTheory generate_theory() {
    // Get a random number between 0 and the number of theories
    int index = rand() % (sizeof(theories) / sizeof(ConspiracyTheory));

    // Return the theory at the random index
    return theories[index];
}

// Print a conspiracy theory
void print_theory(ConspiracyTheory theory) {
    printf("Name: %s\n", theory.name);
    printf("Description: %s\n", theory.description);
    printf("Evidence: %s\n\n", theory.evidence);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random conspiracy theory
    ConspiracyTheory theory = generate_theory();

    // Print the conspiracy theory
    print_theory(theory);

    return 0;
}