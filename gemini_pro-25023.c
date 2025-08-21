//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialize the random number generator
void initRand() {
    srand(time(NULL));
}

// Get a random number between min and max
int randRange(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Generate a random fortune
char* getFortune() {
    // Array of possible fortunes
    char* fortunes[] = {
        "Your future is bright.",
        "You will find success in your endeavors.",
        "Love is in the air.",
        "Expect the unexpected.",
        "Change is coming.",
        "Be careful of what you wish for.",
        "The best is yet to come.",
        "Follow your dreams.",
        "Never give up.",
        "You are stronger than you think."
    };

    // Get a random index
    int index = randRange(0, 9);

    // Return the fortune
    return fortunes[index];
}

// Print a fortune
void printFortune(char* fortune) {
    printf("Your fortune is: %s\n", fortune);
}

// Main function
int main() {
    // Initialize the random number generator
    initRand();

    // Get a random fortune
    char* fortune = getFortune();

    // Print the fortune
    printFortune(fortune);

    return 0;
}