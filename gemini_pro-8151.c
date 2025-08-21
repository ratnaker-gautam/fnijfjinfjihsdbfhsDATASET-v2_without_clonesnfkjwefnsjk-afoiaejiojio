//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// List of conspiracy theories
char *conspiracy_theories[] = {
    "The moon landing was faked.",
    "The Earth is flat.",
    "The government is hiding aliens.",
    "9/11 was an inside job.",
    "The JFK assassination was a conspiracy.",
    "The CIA is involved in drug trafficking.",
    "The Bilderberg Group controls the world.",
    "The Illuminati is a real organization.",
    "The New World Order is coming.",
    "The world is controlled by a secret cabal of elites."
};

// List of evidence
char *evidence[] = {
    "Footage of the moon landing has been tampered with.",
    "There are no stars in the night sky.",
    "Crop circles are created by aliens.",
    "The World Trade Center towers collapsed in an unnatural way.",
    "Lee Harvey Oswald was not the lone gunman.",
    "CIA documents have been released showing involvement in drug trafficking.",
    "The Bilderberg Group meets in secret to discuss global affairs.",
    "The Illuminati has been mentioned in ancient texts.",
    "The New World Order is a plan to create a one-world government.",
    "The elites control the media, the banks, and the government."
};

// Get a random conspiracy theory
char *get_conspiracy_theory() {
    return conspiracy_theories[rand() % 10];
}

// Get a random piece of evidence
char *get_evidence() {
    return evidence[rand() % 10];
}

// Generate a random conspiracy theory
void generate_conspiracy_theory() {
    char *theory = get_conspiracy_theory();
    char *evidence = get_evidence();
    printf("%s\n\n", theory);
    printf("Evidence:\n%s\n\n", evidence);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate 10 random conspiracy theories
    for (int i = 0; i < 10; i++) {
        generate_conspiracy_theory();
    }

    return 0;
}