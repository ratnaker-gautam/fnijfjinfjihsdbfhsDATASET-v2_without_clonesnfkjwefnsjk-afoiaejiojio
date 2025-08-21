//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: modular
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Define the possible conspiracy theories
char *theories[] = {
    "The government is hiding the truth about aliens.",
    "The moon landing was faked.",
    "9/11 was an inside job.",
    "The world is controlled by a secret cabal of elites.",
    "The Illuminati is real."
};

// Define the possible evidence
char *evidence[] = {
    "UFO sightings",
    "Crop circles",
    "Government cover-ups",
    "Secret documents",
    "Eyewitness testimony"
};

// Define the possible conclusions
char *conclusions[] = {
    "The truth is out there.",
    "We are not alone.",
    "The government is lying to us.",
    "The world is a dangerous place.",
    "We need to wake up."
};

// Generate a random conspiracy theory
char *generate_theory() {
    return theories[rand() % 5];
}

// Generate a random piece of evidence
char *generate_evidence() {
    return evidence[rand() % 5];
}

// Generate a random conclusion
char *generate_conclusion() {
    return conclusions[rand() % 5];
}

// Print a random conspiracy theory
void print_theory() {
    char *theory = generate_theory();
    char *evidence = generate_evidence();
    char *conclusion = generate_conclusion();

    printf("**Conspiracy Theory:** %s\n", theory);
    printf("**Evidence:** %s\n", evidence);
    printf("**Conclusion:** %s\n", conclusion);
}

int main() {
    // Initialize the random seed
    srand(time(NULL));

    // Print a random conspiracy theory
    print_theory();

    return 0;
}