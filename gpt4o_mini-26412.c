//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 256
#define NUM_THEORIES 15
#define NUM_ACTORS 10
#define NUM_LOCATIONS 8
#define NUM_OBJECTIVES 6

// A collection of potential theories, actors, locations, and objectives
const char *theories[NUM_THEORIES] = {
    "The moon landing was staged using Hollywood sets!",
    "Birds are actually government drones used for surveillance.",
    "The earth is flat, and they are hiding the edges!",
    "5G technology is actually a mind-control apparatus.",
    "Aliens are living among us as human pop stars.",
    "Time travel is real, and the government has banned it!",
    "The world's chocolate supply is controlled by a secret society.",
    "Dinosaurs are living in Antarctica, kept as pets by world leaders.",
    "All major tech companies are run by a single cabal of octopuses.",
    "Vaccines contain microchips to track your location.",
    "The pyramids were built by extraterrestrial beings.",
    "Mermaids are real, and they're in cahoots with the oceanographers!",
    "Cats are secretly plotting to take over the world.",
    "The internet is an elaborate trap set by AI.",
    "Your pets are actually spies for the intergalactic federation."
};

const char *actors[NUM_ACTORS] = {
    "a celebrity chef",
    "an undercover detective",
    "a retired astronaut",
    "a tech billionaire",
    "a famous musician",
    "a politician from your local area",
    "a conspiracy theorist influencer",
    "an animal whisperer",
    "a historian focused on ancient civilizations",
    "an eccentric inventor"
};

const char *locations[NUM_LOCATIONS] = {
    "in the depths of the Amazon rainforest",
    "beneath the surface of the moon",
    "inside a secret bunker in Nevada",
    "on a remote island in the Pacific Ocean",
    "hidden within the Vatican City",
    "inside the grand pyramids of Giza",
    "underneath a bustling city mall",
    "in an abandoned amusement park"
};

const char *objectives[NUM_OBJECTIVES] = {
    "to control the world’s supply of chocolate",
    "to harness the power of time travel for themselves",
    "to create a new breed of super-intelligent cats",
    "to spread misinformation through social media",
    "to establish a global government run by lizard people",
    "to promote awareness of the hidden truth behind dinosaurs"
};

// Function to generate a random conspiracy theory
void generate_conspiracy_theory() {
    srand(time(0));  // Initialize random number generator based on the current time

    // Randomly select elements from the arrays
    const char *theory = theories[rand() % NUM_THEORIES];
    const char *actor = actors[rand() % NUM_ACTORS];
    const char *location = locations[rand() % NUM_LOCATIONS];
    const char *objective = objectives[rand() % NUM_OBJECTIVES];

    // Output the conspiracy theory in a cheerful manner
    printf("\n🎉🌈 Here’s a delightful conspiracy theory just for you! 🌈🎉\n");
    printf("Did you know that %s %s? 🤫\n", actor, theory);
    printf("It all began %s, where they plotted %s! 🌍✨\n", location, objective);
    printf("Remember, always question what you see! 🕵️‍♂️💭\n");
}

int main() {
    printf("Welcome to the Cheerful Conspiracy Theory Generator! 🎊\n");
    printf("Press Enter to generate a new conspiracy theory, or type 'exit' to quit.\n");

    char input[MAX_LENGTH];

    while (1) {
        fgets(input, sizeof(input), stdin);

        // Check if the user wants to exit
        if (strncmp(input, "exit", 4) == 0) {
            printf("Thanks for joining! Stay curious! 😊✨\n");
            break;
        }

        // Generate a new conspiracy theory
        generate_conspiracy_theory();
    }

    return 0;
}