//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the list of possible conspiracy theories
char *conspiracy_theories[] = {
    "The moon landing was faked.",
    "The Earth is flat.",
    "Aliens are real and have visited Earth.",
    "The government is hiding the truth about UFOs.",
    "The CIA killed JFK.",
    "Elvis is still alive.",
    "The Illuminati controls the world.",
    "9/11 was an inside job.",
    "The Holocaust never happened.",
    "The world is going to end in 2012."
};

// Define the list of possible evidence for the conspiracy theories
char *evidence[] = {
    "There are no stars in the moon landing footage.",
    "The Earth's shadow on the moon is not round.",
    "There are UFOs in the government's possession.",
    "The CIA has a secret history of UFO investigations.",
    "JFK was shot in the head from the front, but the bullet came out of the back.",
    "Elvis was seen alive in Memphis in 1977.",
    "The Illuminati is a real organization with members in high places.",
    "9/11 was a controlled demolition.",
    "There are no records of the Holocaust.",
    "The Mayan calendar predicted the end of the world in 2012."
};

// Get a random conspiracy theory
char *get_conspiracy_theory() {
    return conspiracy_theories[rand() % (sizeof(conspiracy_theories) / sizeof(char *))];
}

// Get a random piece of evidence for the conspiracy theory
char *get_evidence() {
    return evidence[rand() % (sizeof(evidence) / sizeof(char *))];
}

// Generate a random conspiracy theory
char *generate_conspiracy_theory() {
    char *conspiracy_theory = get_conspiracy_theory();
    char *evidence_1 = get_evidence();
    char *evidence_2 = get_evidence();
    char *result = malloc(strlen(conspiracy_theory) + strlen(evidence_1) + strlen(evidence_2) + 3);
    sprintf(result, "%s\nEvidence: %s\n%s", conspiracy_theory, evidence_1, evidence_2);
    return result;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate 10 random conspiracy theories
    for (int i = 0; i < 10; i++) {
        printf("%s\n\n", generate_conspiracy_theory());
    }

    return 0;
}