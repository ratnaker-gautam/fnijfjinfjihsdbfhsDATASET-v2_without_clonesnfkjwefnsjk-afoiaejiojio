//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the list of possible conspiracy theories
char *theories[] = {
    "The moon landing was faked.",
    "The Earth is flat.",
    "9/11 was an inside job.",
    "The government is controlled by aliens.",
    "Bigfoot is real.",
    "The Loch Ness Monster is real.",
    "The Bermuda Triangle is a portal to another dimension.",
    "JFK was assassinated by the CIA.",
    "Elvis Presley is still alive.",
    "The world is going to end in 2012."
};

// Define the list of possible evidences
char *evidences[] = {
    "Secret documents have been leaked.",
    "Eyewitnesses have come forward.",
    "Physical evidence has been found.",
    "The government is covering up the truth.",
    "The media is suppressing the story.",
    "The scientists are lying.",
    "The experts are wrong.",
    "The evidence is overwhelming.",
    "The truth is out there.",
    "You can't handle the truth."
};

// Define the list of possible conclusions
char *conclusions[] = {
    "The conspiracy is real.",
    "The conspiracy is a hoax.",
    "The truth is unknown.",
    "The evidence is inconclusive.",
    "The government is responsible.",
    "The aliens are responsible.",
    "The Illuminati are responsible.",
    "The Freemasons are responsible.",
    "The Bilderberg Group is responsible.",
    "The New World Order is responsible."
};

// Generate a random conspiracy theory
void generate_conspiracy_theory() {
    // Get a random theory
    int theory_index = rand() % 10;
    char *theory = theories[theory_index];

    // Get a random evidence
    int evidence_index = rand() % 10;
    char *evidence = evidences[evidence_index];

    // Get a random conclusion
    int conclusion_index = rand() % 10;
    char *conclusion = conclusions[conclusion_index];

    // Print the conspiracy theory
    printf("**Conspiracy Theory:** %s\n", theory);
    printf("**Evidence:** %s\n", evidence);
    printf("**Conclusion:** %s\n\n", conclusion);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate 10 random conspiracy theories
    for (int i = 0; i < 10; i++) {
        generate_conspiracy_theory();
    }

    return 0;
}