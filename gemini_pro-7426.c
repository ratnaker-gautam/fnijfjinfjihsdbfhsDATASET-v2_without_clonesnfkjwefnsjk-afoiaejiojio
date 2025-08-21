//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define some spooky constants
#define MAX_SCARES 10
#define MIN_SCARES 3
#define MAX_SCREAMS 5
#define MIN_SCREAMS 1

// Define some scary sound effects
char *scary_sounds[] = {
    "BOO!",
    "WA-HAHAHAHA!",
    "OOGA BOOGA!",
    "I'm going to get you!",
    "Help me!"
};

// Define some funny reactions to scares
char *funny_reactions[] = {
    "Oh my gosh, I'm so scared!",
    "I think I just jumped out of my skin!",
    "That was the best scare ever!",
    "I'm going to need a new pair of pants.",
    "That's it, I'm calling the ghostbusters!"
};

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random number of scares
    int num_scares = rand() % (MAX_SCARES - MIN_SCARES + 1) + MIN_SCARES;

    // Loop through the scares
    for (int i = 0; i < num_scares; i++) {
        // Generate a random scare
        int scare_index = rand() % (sizeof(scary_sounds) / sizeof(char *));
        printf("%s\n", scary_sounds[scare_index]);

        // Generate a random number of screams
        int num_screams = rand() % (MAX_SCREAMS - MIN_SCREAMS + 1) + MIN_SCREAMS;

        // Loop through the screams
        for (int j = 0; j < num_screams; j++) {
            // Generate a random reaction
            int reaction_index = rand() % (sizeof(funny_reactions) / sizeof(char *));
            printf("%s\n", funny_reactions[reaction_index]);
        }

        // Give the user a chance to catch their breath
        printf("\n");
    }

    // Thank the user for playing
    printf("Thanks for playing the Haunted House Simulator! I hope you had a spooktacular time.\n");

    return 0;
}