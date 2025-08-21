//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Array of conspiracy theories
char *conspiracy_theories[] = {
    "The moon landing was faked.",
    "The Earth is flat.",
    "Aliens exist and have visited Earth.",
    "The government is controlled by a secret cabal.",
    "9/11 was an inside job.",
    "The JFK assassination was a conspiracy.",
    "The CIA is involved in drug trafficking.",
    "The pharmaceutical industry is suppressing cures for diseases.",
    "Climate change is a hoax.",
    "The world is run by a group of elite pedophiles."
};

// Array of evidence for conspiracy theories
char *evidence[] = {
    "There are no stars in the moon landing footage.",
    "The Earth's shadow on the moon is always a perfect circle.",
    "Crop circles are created by alien spacecraft.",
    "The government has a history of secrecy and deception.",
    "The 9/11 Commission Report has been discredited.",
    "There are eyewitness accounts of a second shooter in the JFK assassination.",
    "The CIA has been linked to drug cartels.",
    "There are patents for cancer cures that have been suppressed.",
    "The climate change data has been manipulated.",
    "There are high-level pedophiles who have been protected by the government."
};

// Array of motives for conspiracy theories
char *motives[] = {
    "To control the population.",
    "To make money.",
    "To hide the truth.",
    "To advance a political agenda.",
    "To create chaos and division.",
    "To protect the powerful.",
    "To satisfy a need for belonging.",
    "To explain the unexplainable.",
    "To distract from the real problems.",
    "To justify violence."
};

// Function to generate a random conspiracy theory
char *generate_conspiracy_theory() {
    // Get a random conspiracy theory from the array
    char *theory = conspiracy_theories[rand() % (sizeof(conspiracy_theories) / sizeof(char *))];

    // Get a random piece of evidence for the conspiracy theory
    char *evidence_item = evidence[rand() % (sizeof(evidence) / sizeof(char *))];

    // Get a random motive for the conspiracy theory
    char *motive = motives[rand() % (sizeof(motives) / sizeof(char *))];

    // Combine the conspiracy theory, evidence, and motive into a single string
    char *conspiracy_theory = malloc(strlen(theory) + strlen(evidence_item) + strlen(motive) + 3);
    sprintf(conspiracy_theory, "%s: %s. Motive: %s", theory, evidence_item, motive);

    // Return the conspiracy theory
    return conspiracy_theory;
}

// Function to print the conspiracy theory
void print_conspiracy_theory(char *conspiracy_theory) {
    // Print the conspiracy theory to the console
    printf("%s\n", conspiracy_theory);

    // Free the memory allocated for the conspiracy theory
    free(conspiracy_theory);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random conspiracy theory
    char *conspiracy_theory = generate_conspiracy_theory();

    // Print the conspiracy theory
    print_conspiracy_theory(conspiracy_theory);

    return 0;
}