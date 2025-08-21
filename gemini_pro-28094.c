//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define arrays of conspiracy theories
char *government_theories[] = {
    "The government is controlled by a secret cabal of reptilian humanoids.",
    "The government is using mind control techniques to manipulate the population.",
    "The government is suppressing evidence of alien life.",
    "The government is planning a false flag event to justify a crackdown on civil liberties.",
    "The government is secretly involved in the drug trade."
};

char *celebrity_theories[] = {
    "Elvis Presley is still alive.",
    "Marilyn Monroe was murdered by the CIA.",
    "Lady Gaga is a member of the Illuminati.",
    "Tom Hanks is a vampire.",
    "Beyoncé is a secret agent for the United Nations."
};

char *historical_theories[] = {
    "The moon landing was faked.",
    "The JFK assassination was a conspiracy.",
    "The Titanic was sunk by an iceberg on purpose.",
    "The Great Fire of London was started by the British government.",
    "The Black Death was caused by a virus created in a Chinese laboratory."
};

// Generate a random number between 0 and the length of an array
int random_index(int length) {
    return rand() % length;
}

// Get a random conspiracy theory from an array
char *get_random_theory(char **array, int length) {
    int index = random_index(length);
    return array[index];
}

// Generate a random conspiracy theory
char *generate_conspiracy_theory() {
    // Get a random type of conspiracy theory
    int type = random_index(3);

    // Get a random conspiracy theory from the appropriate array
    char *theory;
    switch (type) {
        case 0:
            theory = get_random_theory(government_theories, sizeof(government_theories) / sizeof(char *));
            break;
        case 1:
            theory = get_random_theory(celebrity_theories, sizeof(celebrity_theories) / sizeof(char *));
            break;
        case 2:
            theory = get_random_theory(historical_theories, sizeof(historical_theories) / sizeof(char *));
            break;
    }

    // Return the conspiracy theory
    return theory;
}

// Print a conspiracy theory
void print_conspiracy_theory(char *theory) {
    printf("Conspiracy Theory: %s\n", theory);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate and print 10 conspiracy theories
    for (int i = 0; i < 10; i++) {
        char *theory = generate_conspiracy_theory();
        print_conspiracy_theory(theory);
    }

    return 0;
}