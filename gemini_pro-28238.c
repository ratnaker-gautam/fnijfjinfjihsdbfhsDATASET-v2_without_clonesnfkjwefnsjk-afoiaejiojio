//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define an enumeration of possible fortunes
enum fortune {
    LUCKY,
    UNLUCKY,
    NEUTRAL
};

// Generate a random fortune
enum fortune generate_fortune() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Generate a random number between 0 and 2
    int random_number = rand() % 3;

    // Return the corresponding fortune
    switch (random_number) {
        case 0:
            return LUCKY;
        case 1:
            return UNLUCKY;
        case 2:
            return NEUTRAL;
        default:
            return LUCKY; // Default to a lucky fortune
    }
}

// Print a fortune to the console
void print_fortune(enum fortune fortune) {
    switch (fortune) {
        case LUCKY:
            printf("You are in luck today!\n");
            break;
        case UNLUCKY:
            printf("Be careful today, bad luck is on your side.\n");
            break;
        case NEUTRAL:
            printf("Your fortune is neutral today.\n");
            break;
    }
}

// Main function
int main() {
    // Generate a random fortune
    enum fortune fortune = generate_fortune();

    // Print the fortune to the console
    print_fortune(fortune);

    return 0;
}