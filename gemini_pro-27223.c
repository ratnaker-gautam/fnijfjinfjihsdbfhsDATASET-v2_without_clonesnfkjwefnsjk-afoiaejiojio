//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the possible conspiracy theories
char *theories[] = {
    "The moon landing was faked.",
    "Aliens are living among us.",
    "The government is hiding the cure for cancer.",
    "The world is controlled by a secret cabal of elites.",
    "We are all living in a simulation.",
    "JFK was assassinated by the CIA.",
    "Princess Diana was murdered by the British royal family.",
    "Elvis Presley is still alive.",
    "9/11 was an inside job.",
    "The Holocaust is a hoax."
};

// Define the possible evidence for the conspiracy theories
char *evidence[] = {
    "There are no stars in the moon landing photos.",
    "Crop circles are created by aliens.",
    "Cancer patients are being denied access to experimental treatments.",
    "The Bilderberg Group is a secret organization that controls the world.",
    "The Matrix movies are based on reality.",
    "Lee Harvey Oswald was a patsy.",
    "The British royal family is involved in human trafficking.",
    "Elvis Presley was seen alive after his supposed death.",
    "The World Trade Center was brought down by controlled demolition.",
    "The Nazis never built gas chambers."
};

// Get a random number between 0 and 9
int get_random_number() {
    return rand() % 10;
}

// Generate a random conspiracy theory
char *generate_conspiracy_theory() {
    int theory_index = get_random_number();
    return theories[theory_index];
}

// Generate random evidence for a conspiracy theory
char *generate_evidence() {
    int evidence_index = get_random_number();
    return evidence[evidence_index];
}

// Print a random conspiracy theory and its evidence
void print_conspiracy_theory() {
    char *theory = generate_conspiracy_theory();
    char *evidence = generate_evidence();
    printf("Conspiracy Theory: %s\n", theory);
    printf("Evidence: %s\n\n", evidence);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Print 10 random conspiracy theories and their evidence
    for (int i = 0; i < 10; i++) {
        print_conspiracy_theory();
    }

    return 0;
}