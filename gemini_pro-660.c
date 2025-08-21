//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Array of conspiracy theories
char *conspiracy_theories[] = {
    "The moon landing was faked.",
    "The government is controlled by aliens.",
    "9/11 was an inside job.",
    "The Earth is flat.",
    "Vaccines cause autism.",
    "The Illuminati is a real organization.",
    "The Bilderberg Group is a secret society that controls the world.",
    "The world is going to end in 2012.",
    "The CIA is responsible for the assassination of John F. Kennedy.",
    "Elvis Presley is still alive."
};

// Array of evidence supporting the conspiracy theories
char *evidence[] = {
    "There are no stars in the moon landing photos.",
    "The aliens have been seen in government buildings.",
    "The World Trade Center buildings collapsed too quickly.",
    "The Earth's shadow on the moon is always a perfect circle.",
    "There are cases of autism that have been linked to vaccines.",
    "There are secret documents that prove the Illuminati exists.",
    "The Bilderberg Group has been meeting in secret for decades.",
    "The Mayans predicted the end of the world in 2012.",
    "The CIA has a long history of assassinations.",
    "Elvis Presley has been seen alive in recent years."
};

// Function to generate a random conspiracy theory
char *generate_conspiracy_theory() {
    // Get a random number between 0 and the number of conspiracy theories
    int random_index = rand() % (sizeof(conspiracy_theories) / sizeof(char *));

    // Return the conspiracy theory at the random index
    return conspiracy_theories[random_index];
}

// Function to generate random evidence supporting the conspiracy theory
char *generate_evidence() {
    // Get a random number between 0 and the number of evidence items
    int random_index = rand() % (sizeof(evidence) / sizeof(char *));

    // Return the evidence item at the random index
    return evidence[random_index];
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random conspiracy theory
    char *conspiracy_theory = generate_conspiracy_theory();

    // Generate random evidence supporting the conspiracy theory
    char *evidence = generate_evidence();

    // Print the conspiracy theory and the evidence
    printf("Conspiracy theory: %s\n", conspiracy_theory);
    printf("Evidence: %s\n", evidence);

    return 0;
}