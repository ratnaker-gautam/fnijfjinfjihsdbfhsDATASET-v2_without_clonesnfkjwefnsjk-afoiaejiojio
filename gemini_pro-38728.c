//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the arrays of conspiracy theory elements
char *subjects[] = {
    "9/11",
    "JFK assassination",
    "Moon landing",
    "Area 51",
    "Roswell UFO",
    "Bigfoot",
    "Loch Ness Monster",
    "Flat Earth",
    "Illuminati",
    "New World Order"
};

char *objects[] = {
    "government",
    "scientists",
    "media",
    "aliens",
    "secret societies",
    "elites",
    "reptilians",
    "demons",
    "Big Pharma",
    "the deep state"
};

char *actions[] = {
    "covered up",
    "faked",
    "suppressed",
    "staged",
    "manipulated",
    "controlled",
    "brainwashed",
    "infiltrated",
    "assassinated",
    "stolen"
};

char *reasons[] = {
    "power",
    "greed",
    "control",
    "fear",
    "profit",
    "agenda",
    "cover-up",
    "distraction",
    "deception",
    "manipulation"
};

// Function to generate a random conspiracy theory
char *generate_conspiracy_theory() {
    // Get the current time as a seed for the random number generator
    srand(time(NULL));

    // Generate random indices for the arrays
    int subject_index = rand() % 10;
    int object_index = rand() % 10;
    int action_index = rand() % 10;
    int reason_index = rand() % 10;

    // Combine the elements into a conspiracy theory string
    char *conspiracy_theory = malloc(256);
    sprintf(conspiracy_theory, "The %s was %s by the %s to %s for reasons of %s.",
        subjects[subject_index],
        actions[action_index],
        objects[object_index],
        reasons[reason_index]);

    // Return the conspiracy theory string
    return conspiracy_theory;
}

// Main function
int main() {
    // Generate a random conspiracy theory
    char *conspiracy_theory = generate_conspiracy_theory();

    // Print the conspiracy theory to the console
    printf("Random conspiracy theory: %s\n", conspiracy_theory);

    // Free the memory allocated for the conspiracy theory string
    free(conspiracy_theory);

    // Return 0 to indicate successful execution
    return 0;
}