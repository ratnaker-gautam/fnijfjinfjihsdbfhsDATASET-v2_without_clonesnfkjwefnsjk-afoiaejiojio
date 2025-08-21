//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// List of random conspiracy theories
char *conspiracy_theories[] = {
    "The moon landing was faked.",
    "Aliens control the world government.",
    "The government is hiding a cure for cancer.",
    "The Illuminati are a real secret society.",
    "9/11 was an inside job.",
    "The world is flat.",
    "Vaccines cause autism.",
    "The government is spraying us with mind control chemicals.",
    "The earth is hollow.",
    "The government is hiding evidence of UFOs."
};

// List of random evidence
char *evidence[] = {
    "A video of a man walking on the moon with a flag that says 'Made in China'.",
    "A photo of a spaceship landing in the White House lawn.",
    "A document that proves the government has been working on a cure for cancer for decades.",
    "A list of names of members of the Illuminati.",
    "A video of a plane flying into the Pentagon that looks like a missile.",
    "A photo of a map of the world that shows it is flat.",
    "A study that shows that vaccines cause autism.",
    "A video of a man spraying chemicals from a plane.",
    "A photo of a hole in the earth that leads to a hidden world.",
    "A video of a UFO landing in a field."
};

// Generate a random conspiracy theory
char *generate_conspiracy_theory() {
    // Get a random number
    int random_number = rand() % 10;

    // Return a random conspiracy theory
    return conspiracy_theories[random_number];
}

// Generate random evidence
char *generate_evidence() {
    // Get a random number
    int random_number = rand() % 10;

    // Return random evidence
    return evidence[random_number];
}

// Print a random conspiracy theory and its evidence
void print_conspiracy_theory() {
    // Generate a random conspiracy theory
    char *conspiracy_theory = generate_conspiracy_theory();

    // Generate random evidence
    char *evidence = generate_evidence();

    // Print the conspiracy theory and its evidence
    printf("Conspiracy Theory: %s\n", conspiracy_theory);
    printf("Evidence: %s\n", evidence);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Print a random conspiracy theory and its evidence 10 times
    for (int i = 0; i < 10; i++) {
        print_conspiracy_theory();
        printf("\n");
    }

    return 0;
}