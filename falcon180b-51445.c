//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of possible outcomes
#define NUM_OUTCOMES 6

// Define the possible outcomes
enum {
    PEACE = 1,
    INVASION = 2,
    WAR = 3,
    NUCLEAR_WAR = 4,
    EXTERMINATION = 5,
    UNKNOWN = 6
};

// Function to generate a random number between 1 and 6
int generateRandomNumber() {
    return rand() % NUM_OUTCOMES + 1;
}

// Function to print the possible outcomes
void printOutcomes() {
    printf("Possible outcomes:\n");
    printf("1. Peace\n");
    printf("2. Invasion\n");
    printf("3. War\n");
    printf("4. Nuclear war\n");
    printf("5. Extermination\n");
    printf("6. Unknown\n");
}

// Function to simulate an alien invasion probability
int simulateAlienInvasion() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Generate a random number between 1 and 6
    int randomNumber = generateRandomNumber();

    // Print the outcome
    switch (randomNumber) {
        case PEACE:
            printf("The aliens come in peace.\n");
            break;
        case INVASION:
            printf("The aliens have invaded Earth!\n");
            break;
        case WAR:
            printf("A war has started between humans and aliens.\n");
            break;
        case NUCLEAR_WAR:
            printf("A nuclear war has started between humans and aliens.\n");
            break;
        case EXTERMINATION:
            printf("The aliens have exterminated all life on Earth.\n");
            break;
        case UNKNOWN:
            printf("The outcome is unknown.\n");
            break;
    }

    // Return the outcome
    return randomNumber;
}

int main() {
    // Print the possible outcomes
    printOutcomes();

    // Simulate an alien invasion
    int outcome = simulateAlienInvasion();

    // Print the outcome
    printf("The outcome of the alien invasion is: %d\n", outcome);

    return 0;
}