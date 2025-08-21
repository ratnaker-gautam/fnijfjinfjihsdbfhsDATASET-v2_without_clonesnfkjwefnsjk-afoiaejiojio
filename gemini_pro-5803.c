//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random fortune
char *generate_fortune() {
    // Array of possible fortunes
    char *fortunes[] = {
        "You will have a long and happy life.",
        "You will be successful in your career.",
        "You will find true love.",
        "You will have many children.",
        "You will win a lot of money.",
        "You will travel the world.",
        "You will make a difference in the world.",
        "You will be remembered for your kindness.",
        "You will be happy and content.",
        "You will live a long and fulfilling life."
    };

    // Get a random index
    int index = rand_range(0, 9);

    // Return the fortune at the random index
    return fortunes[index];
}

// Recursive function to tell a fortune
void tell_fortune(int depth) {
    // Print the fortune
    printf("%s\n", generate_fortune());

    // If the depth is greater than 0, tell another fortune
    if (depth > 0) {
        tell_fortune(depth - 1);
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Tell the fortune
    tell_fortune(3);

    return 0;
}