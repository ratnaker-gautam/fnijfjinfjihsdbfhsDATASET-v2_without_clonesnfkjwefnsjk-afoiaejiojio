//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_THEORIES 15
#define MAX_THEORY_LENGTH 500

// Array of conspiracy theories
char *theories[] = {
    "The moon landing was a hoax.",
    "9/11 was an inside job.",
    "JFK was assassinated by the CIA.",
    "The Earth is flat.",
    "Reptilians control the world.",
    "Chemtrails are used to mind control the population.",
    "The government is hiding the truth about UFOs.",
    "The Illuminati is a real organization that controls the world.",
    "The world is going to end in 2012.",
    "The vaccines are causing autism.",
    "The fluoride in our water is being used to control us.",
    "The chemtrails are making us sick.",
    "The government is spying on us through our phones.",
    "The NSA is collecting all of our data.",
    "The world is controlled by a cabal of Satan-worshipping pedophiles."
};

// Function to generate a random conspiracy theory
char *generate_conspiracy_theory() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random index into the array of theories
    int index = rand() % NUM_THEORIES;

    // Return the conspiracy theory at the random index
    return theories[index];
}

// Main function
int main() {
    // Generate a random conspiracy theory
    char *theory = generate_conspiracy_theory();

    // Print the conspiracy theory
    printf("My dear Watson, I believe I have stumbled upon a most curious and outlandish conspiracy theory:\n\n%s\n\n", theory);

    // Return 0 to indicate successful execution
    return 0;
}