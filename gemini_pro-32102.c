//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// List of possible conspiracy theories
char *conspiracy_theories[] = {
    "The moon landing was faked.",
    "The government is hiding aliens.",
    "9/11 was an inside job.",
    "The Illuminati controls the world.",
    "Bigfoot is real.",
    "The Loch Ness Monster is real.",
    "The Bermuda Triangle is a portal to another dimension.",
    "The Earth is flat.",
    "The vaccine is a plot to control the population.",
    "Climate change is a hoax."
};

// List of possible motives
char *motives[] = {
    "To hide the truth.",
    "To control the population.",
    "To make money.",
    "For power.",
    "For fun."
};

// List of possible perpetrators
char *perpetrators[] = {
    "The government.",
    "The Illuminati.",
    "Big corporations.",
    "The media.",
    "The rich and powerful."
};

// Function to generate a random conspiracy theory
char *generate_conspiracy_theory() {
    // Get a random conspiracy theory
    char *conspiracy_theory = conspiracy_theories[rand() % (sizeof(conspiracy_theories) / sizeof(char *))];

    // Get a random motive
    char *motive = motives[rand() % (sizeof(motives) / sizeof(char *))];

    // Get a random perpetrator
    char *perpetrator = perpetrators[rand() % (sizeof(perpetrators) / sizeof(char *))];

    // Combine the conspiracy theory, motive, and perpetrator into a single string
    char *full_conspiracy_theory = malloc(strlen(conspiracy_theory) + strlen(motive) + strlen(perpetrator) + 3);
    sprintf(full_conspiracy_theory, "%s because %s did it %s", conspiracy_theory, motive, perpetrator);

    return full_conspiracy_theory;
}

// Function to print a conspiracy theory
void print_conspiracy_theory(char *conspiracy_theory) {
    printf("%s\n", conspiracy_theory);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random conspiracy theory
    char *conspiracy_theory = generate_conspiracy_theory();

    // Print the conspiracy theory
    print_conspiracy_theory(conspiracy_theory);

    // Free the memory allocated for the conspiracy theory
    free(conspiracy_theory);

    return 0;
}