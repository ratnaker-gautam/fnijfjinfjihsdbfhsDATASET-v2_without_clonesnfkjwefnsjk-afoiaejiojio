//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the possible conspiracy theories
const char *conspiracy_theories[] = {
    "The moon landing was faked.",
    "Aliens are real and they visit Earth regularly.",
    "The government is secretly controlled by a cabal of evil overlords.",
    "The world is flat.",
    "Climate change is a hoax.",
    "JFK was assassinated by the CIA.",
    "Princess Diana was murdered by the British royal family.",
    "The Bilderberg Group is a secret society that controls the world.",
    "The Illuminati is a real organization that controls the world.",
    "The New World Order is a conspiracy to establish a one-world government."
};

// Define the possible evidence for the conspiracy theories
const char *conspiracy_evidence[] = {
    "Footage of the moon landing is full of inconsistencies.",
    "There are numerous reports of UFO sightings.",
    "The government has a history of secrecy and cover-ups.",
    "There is no scientific evidence to support the theory that the Earth is round.",
    "Climate change data has been manipulated by scientists.",
    "The CIA has a history of involvement in assassinations.",
    "The British royal family has a history of scandals and cover-ups.",
    "The Bilderberg Group is a secretive organization that meets in private.",
    "The Illuminati is mentioned in numerous historical documents.",
    "The New World Order is a goal that has been expressed by many world leaders."
};

// Get a random conspiracy theory
char *get_random_conspiracy_theory() {
    return conspiracy_theories[rand() % (sizeof(conspiracy_theories) / sizeof(char *))];
}

// Get a random piece of evidence for a conspiracy theory
char *get_random_conspiracy_evidence() {
    return conspiracy_evidence[rand() % (sizeof(conspiracy_evidence) / sizeof(char *))];
}

// Generate a random conspiracy theory and its evidence
void generate_conspiracy_theory() {
    // Get a random conspiracy theory
    char *conspiracy_theory = get_random_conspiracy_theory();

    // Get a random piece of evidence for the conspiracy theory
    char *conspiracy_evidence = get_random_conspiracy_evidence();

    // Print the conspiracy theory and its evidence
    printf("**Conspiracy Theory:** %s\n", conspiracy_theory);
    printf("**Evidence:** %s\n", conspiracy_evidence);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate 10 random conspiracy theories
    for (int i = 0; i < 10; i++) {
        generate_conspiracy_theory();
        printf("\n");
    }

    return 0;
}