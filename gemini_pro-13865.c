//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// List of random conspiracy theories
char *conspiracy_theories[] = {
    "The moon landing was faked.",
    "The Earth is flat.",
    "Aliens are real and live among us.",
    "The government is controlled by a secret cabal.",
    "The Illuminati is a real organization.",
    "JFK was assassinated by a conspiracy.",
    "Princess Diana was murdered.",
    "The 9/11 attacks were an inside job.",
    "Climate change is a hoax.",
    "COVID-19 was created in a lab.",
    "The vaccines are harmful.",
    "The world is run by a shadow government.",
    "The Bilderberg Group is a real thing.",
    "The Rothschilds control the world.",
    "The New World Order is coming.",
    "The Matrix is real.",
    "We are living in a simulation.",
    "The Earth is hollow.",
    "The universe is a hologram.",
    "Time travel is possible.",
    "The end of the world is coming.",
    "The future is already written.",
    "We are all living in a dream.",
    "Nothing is real.",
};

// List of random reasons
char *reasons[] = {
    "because the government is lying to us.",
    "because the media is controlled by the elite.",
    "because the truth is too dangerous for us to know.",
    "because they want to keep us in the dark.",
    "because they want to control us.",
    "because they are afraid of us.",
    "because they are evil.",
    "because they are aliens.",
    "because they are robots.",
    "because they are demons.",
    "because they are time travelers.",
    "because they are from the future.",
    "because they are from another dimension.",
    "because they are from the Matrix.",
    "because they are from the simulation.",
    "because they are from the hollow Earth.",
    "because they are from the hologram universe.",
    "because they are from the end of the world.",
    "because they are from the future.",
    "because they are from the future.",
    "because they are from the future.",
    "because they are from the future.",
    "because they are from the future.",
    "because they are from the future.",
    "because they are from the future.",
};

// Function to generate a random conspiracy theory
char *generate_conspiracy_theory() {
    // Get a random conspiracy theory
    int conspiracy_theory_index = rand() % (sizeof(conspiracy_theories) / sizeof(char *));
    char *conspiracy_theory = conspiracy_theories[conspiracy_theory_index];

    // Get a random reason
    int reason_index = rand() % (sizeof(reasons) / sizeof(char *));
    char *reason = reasons[reason_index];

    // Combine the conspiracy theory and reason
    char *conspiracy_theory_with_reason = malloc(strlen(conspiracy_theory) + strlen(reason) + 3);
    sprintf(conspiracy_theory_with_reason, "%s %s", conspiracy_theory, reason);

    // Return the conspiracy theory
    return conspiracy_theory_with_reason;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random conspiracy theory
    char *conspiracy_theory = generate_conspiracy_theory();

    // Print the conspiracy theory
    printf("%s\n", conspiracy_theory);

    // Free the allocated memory
    free(conspiracy_theory);

    return 0;
}