//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the arrays of conspiracy theories
char *government_theories[] = {
    "The government is secretly controlled by aliens.",
    "The government is suppressing a cure for cancer.",
    "The government is using mind control to manipulate the population.",
    "The government is planning to stage a false flag attack to justify a war.",
    "The government is using social media to spy on its citizens."
};

char *celebrity_theories[] = {
    "Elvis Presley is still alive.",
    "Michael Jackson faked his death.",
    "Beyoncé is a member of the Illuminati.",
    "Tom Cruise is a robot.",
    "Kanye West is a time traveler."
};

char *scientific_theories[] = {
    "The Earth is flat.",
    "The Moon landing was faked.",
    "Climate change is a hoax.",
    "Vaccines cause autism.",
    "Evolution is a myth."
};

// Generate a random conspiracy theory
char *generate_conspiracy_theory() {
    // Get a random number to determine the type of conspiracy theory
    int type = rand() % 3;

    // Get a random number to determine the specific conspiracy theory
    int index = rand() % 5;

    // Return the conspiracy theory
    switch (type) {
        case 0:
            return government_theories[index];
        case 1:
            return celebrity_theories[index];
        case 2:
            return scientific_theories[index];
        default:
            return "Error: Invalid conspiracy theory type.";
    }
}

// Print a random conspiracy theory
void print_conspiracy_theory() {
    // Generate a random conspiracy theory
    char *conspiracy_theory = generate_conspiracy_theory();

    // Print the conspiracy theory
    printf("%s\n", conspiracy_theory);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Print a random conspiracy theory
    print_conspiracy_theory();

    return 0;
}