//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declare an array of conspiracy theories
const char *conspiracy_theories[] = {
    "The moon landing was faked.",
    "The Earth is flat.",
    "The government is hiding the truth about aliens.",
    "The Illuminati is a real thing.",
    "Chemtrails are a real thing.",
    "The world is run by a secret cabal of elites.",
    "The media is controlled by the government.",
    "The pharmaceutical industry is suppressing cures for cancer.",
    "The 9/11 attacks were an inside job.",
    "The COVID-19 pandemic is a hoax.",
};

// Declare an array of evidence
const char *evidence[] = {
    "I saw it on the internet.",
    "My uncle works for the government and he told me.",
    "I have a friend who knows someone who knows someone who was there.",
    "There's a documentary about it on YouTube.",
    "I read a book about it.",
    "I just know it's true.",
};

// Get a random conspiracy theory
char *get_random_conspiracy_theory() {
    srand(time(NULL));
    int index = rand() % (sizeof(conspiracy_theories) / sizeof(char *));
    return conspiracy_theories[index];
}

// Get a random piece of evidence
char *get_random_evidence() {
    srand(time(NULL));
    int index = rand() % (sizeof(evidence) / sizeof(char *));
    return evidence[index];
}

// Generate a random conspiracy theory
void generate_conspiracy_theory() {
    // Get a random conspiracy theory
    char *conspiracy_theory = get_random_conspiracy_theory();

    // Get a random piece of evidence
    char *evidence = get_random_evidence();

    // Print the conspiracy theory
    printf("Conspiracy theory: %s\n", conspiracy_theory);

    // Print the evidence
    printf("Evidence: %s\n", evidence);
}

int main() {
    // Generate 10 random conspiracy theories
    for (int i = 0; i < 10; i++) {
        generate_conspiracy_theory();
        printf("\n");
    }

    return 0;
}