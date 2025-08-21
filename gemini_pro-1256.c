//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the possible conspiracy theories
char *theories[] = {
    "The moon landing was faked by the US government.",
    "The assassination of JFK was a CIA plot.",
    "9/11 was an inside job.",
    "The earth is flat.",
    "Aliens have visited earth.",
    "The government is controlled by a secret cabal of reptilian humanoids.",
    "The Illuminati is a real organization that controls the world.",
    "The chemtrails are being used to control the population.",
    "The vaccines are designed to cause autism.",
    "The world is going to end in 2012."
};

// Define the possible evidence for the conspiracy theories
char *evidence[] = {
    "There are no stars in the moon landing photos.",
    "The Zapruder film shows JFK's head exploding from the front, not the back.",
    "The Twin Towers collapsed in a way that is consistent with controlled demolition.",
    "The earth's shadow on the moon is always round, even though the earth is not a perfect sphere.",
    "There are eyewitness accounts of alien abductions.",
    "The government has a history of conducting secret experiments on its own citizens.",
    "The Illuminati has been mentioned in numerous historical documents.",
    "The chemtrails contain chemicals that are known to be harmful to human health.",
    "The vaccines contain ingredients that have been linked to autism.",
    "The Mayan calendar predicts the end of the world in 2012."
};

// Generate a random conspiracy theory
char *generate_theory() {
    int index = rand() % (sizeof(theories) / sizeof(char *));
    return theories[index];
}

// Generate random evidence for the conspiracy theory
char *generate_evidence() {
    int index = rand() % (sizeof(evidence) / sizeof(char *));
    return evidence[index];
}

// Print the conspiracy theory and evidence
void print_conspiracy(char *theory, char *evidence) {
    printf("Conspiracy theory: %s\n", theory);
    printf("Evidence: %s\n", evidence);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random conspiracy theory and evidence
    char *theory = generate_theory();
    char *evidence = generate_evidence();

    // Print the conspiracy theory and evidence
    print_conspiracy(theory, evidence);

    return 0;
}