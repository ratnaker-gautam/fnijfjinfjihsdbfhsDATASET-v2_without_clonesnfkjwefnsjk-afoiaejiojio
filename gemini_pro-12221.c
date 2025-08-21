//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Initialize the random number generator
void init_rand() {
    srand(time(NULL));
}

// Generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Generate a random fortune
char *generate_fortune() {
    // Define an array of possible fortunes
    char *fortunes[] = {
        "You will find success in your endeavors.",
        "A new love is on the horizon.",
        "Be careful of what you wish for.",
        "Your dreams will come true if you believe in yourself.",
        "You are stronger than you think.",
        "Don't give up on your goals.",
        "The future is bright for you.",
        "You have the power to make a difference in the world.",
        "Believe in yourself and all that you are.",
        "You are capable of anything you set your mind to."
    };

    // Generate a random index into the array
    int index = rand_range(0, 9);

    // Return the fortune at the generated index
    return fortunes[index];
}

// Main function
int main() {
    // Initialize the random number generator
    init_rand();

    // Generate a random fortune
    char *fortune = generate_fortune();

    // Print the fortune
    printf("Your fortune is: %s\n", fortune);

    return 0;
}