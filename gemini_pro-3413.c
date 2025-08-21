//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: expert-level
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Array of possible conspiracy theories
const char *conspiracy_theories[] = {
    "The Earth is flat.",
    "The moon landing was faked.",
    "9/11 was an inside job.",
    "Aliens are real and have visited Earth.",
    "JFK was assassinated by the CIA.",
    "Elvis Presley is still alive.",
    "The Illuminati controls the world.",
    "Bigfoot is real.",
    "The government is hiding the truth about UFOs.",
    "Chemtrails are being used to control the population."
};

// Array of possible suspects
const char *suspects[] = {
    "the government",
    "the military",
    "the Illuminati",
    "the Bilderberg Group",
    "secret societies",
    "the media",
    "the pharmaceutical industry",
    "the oil industry",
    "the New World Order",
    "the Zionists"
};

// Array of possible motives
const char *motives[] = {
    "to control the population",
    "to hide the truth",
    "to make money",
    "to gain power",
    "to promote a new world order",
    "to destroy the world",
    "to enslave humanity",
    "to create a new race of superhumans",
    "to make us all into robots",
    "to take over the world"
};

// Function to generate a random conspiracy theory
const char *generate_conspiracy_theory() {
    // Get a random conspiracy theory
    int theory_index = rand() % 10;
    const char *theory = conspiracy_theories[theory_index];

    // Get a random suspect
    int suspect_index = rand() % 10;
    const char *suspect = suspects[suspect_index];

    // Get a random motive
    int motive_index = rand() % 10;
    const char *motive = motives[motive_index];

    // Create the conspiracy theory
    char conspiracy_theory[256];
    sprintf(conspiracy_theory, "%s is responsible for %s in order to %s.", suspect, theory, motive);

    return conspiracy_theory;
}

int main() {
    // Set the random seed
    srand(time(NULL));

    // Generate 10 random conspiracy theories
    for (int i = 0; i < 10; i++) {
        const char *conspiracy_theory = generate_conspiracy_theory();

        // Print the conspiracy theory
        printf("%s\n", conspiracy_theory);
    }

    return 0;
}