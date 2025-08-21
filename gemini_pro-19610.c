//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// List of possible conspiracy theories
char *theories[] = {
    "The moon landing was faked.",
    "Aliens control the government.",
    "The Earth is flat.",
    "9/11 was an inside job.",
    "The Illuminati controls the world.",
    "The CIA killed JFK.",
    "Elvis is still alive.",
    "Bigfoot is real.",
    "The Loch Ness Monster is real.",
    "The Bermuda Triangle is a portal to another dimension."
};

// List of possible evidence
char *evidence[] = {
    "Footage of the moon landing is clearly faked.",
    "Extraterrestrial bodies have been found in government facilities.",
    "There is no photographic evidence of the Earth being round.",
    "The official story of 9/11 has too many holes.",
    "The Illuminati has been mentioned in many ancient texts.",
    "The CIA has a long history of involvement in assassinations.",
    "Elvis's body was never found.",
    "There have been numerous sightings of Bigfoot.",
    "Sonar readings have detected a large object in Loch Ness.",
    "The Bermuda Triangle has a history of mysterious disappearances."
};

// List of possible suspects
char *suspects[] = {
    "The government",
    "Aliens",
    "The Illuminati",
    "The CIA",
    "Bigfoot",
    "The Loch Ness Monster",
    "The Bermuda Triangle",
    "Elvis",
    "JFK",
    "The moon"
};

// Function to generate a random conspiracy theory
char *generate_theory() {
    // Get a random index for the theory, evidence, and suspect lists
    int theory_index = rand() % (sizeof(theories) / sizeof(char *));
    int evidence_index = rand() % (sizeof(evidence) / sizeof(char *));
    int suspect_index = rand() % (sizeof(suspects) / sizeof(char *));

    // Format the conspiracy theory
    char *theory = malloc(512);
    sprintf(theory, "%s because %s and %s is involved.", theories[theory_index], evidence[evidence_index], suspects[suspect_index]);

    return theory;
}

int main() {
    // Initialize the random seed
    srand(time(NULL));

    // Generate a random conspiracy theory
    char *theory = generate_theory();

    // Print the conspiracy theory
    printf("%s\n", theory);

    // Free the memory allocated for the theory
    free(theory);

    return 0;
}