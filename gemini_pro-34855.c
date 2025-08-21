//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the list of conspiracy theories
char *conspiracy_theories[] = {
    "The moon landing was faked.",
    "The Earth is flat.",
    "Aliens are among us.",
    "The government is hiding the truth about UFOs.",
    "The Illuminati is a real thing.",
    "9/11 was an inside job.",
    "The world is run by a secret cabal of lizard people.",
    "The vaccines are dangerous.",
    "The chemtrails are poisoning us.",
    "The Bilderberg Group is controlling the world."
};

// Define the list of adjectives
char *adjectives[] = {
    "secret",
    "hidden",
    "mysterious",
    "sinister",
    "dark",
    "shadowy",
    "unknown",
    "unseen",
    "unveiled",
    "uncovered"
};

// Define the list of nouns
char *nouns[] = {
    "government",
    "aliens",
    "UFOs",
    "Illuminati",
    "lizard people",
    "vaccines",
    "chemtrails",
    "Bilderberg Group",
    "cabal",
    "truth"
};

// Generate a random conspiracy theory
void generate_conspiracy_theory() {
    // Get a random conspiracy theory
    int conspiracy_theory_index = rand() % (sizeof(conspiracy_theories) / sizeof(char *));
    char *conspiracy_theory = conspiracy_theories[conspiracy_theory_index];

    // Get a random adjective
    int adjective_index = rand() % (sizeof(adjectives) / sizeof(char *));
    char *adjective = adjectives[adjective_index];

    // Get a random noun
    int noun_index = rand() % (sizeof(nouns) / sizeof(char *));
    char *noun = nouns[noun_index];

    // Combine the conspiracy theory, adjective, and noun to form the final conspiracy theory
    char *final_conspiracy_theory = malloc(strlen(conspiracy_theory) + strlen(adjective) + strlen(noun) + 3);
    sprintf(final_conspiracy_theory, "%s %s %s", adjective, conspiracy_theory, noun);

    // Print the final conspiracy theory
    printf("%s\n", final_conspiracy_theory);

    // Free the memory allocated for the final conspiracy theory
    free(final_conspiracy_theory);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate 10 random conspiracy theories
    for (int i = 0; i < 10; i++) {
        generate_conspiracy_theory();
    }

    return 0;
}