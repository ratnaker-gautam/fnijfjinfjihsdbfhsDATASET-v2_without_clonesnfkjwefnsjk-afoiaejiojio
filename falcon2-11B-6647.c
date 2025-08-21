//Falcon2-11B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Function to generate random conspiracy theory
void generateConspiracyTheory() {
    // Seed the random number generator
    srand(time(0));

    // Random number to pick the topic
    int topic = rand() % 4 + 1;
    switch (topic) {
        case 1:
            printf("Conspiracy Theory #1: The government is controlling our minds through chemtrails.\n");
            break;
        case 2:
            printf("Conspiracy Theory #2: The moon landing was faked by NASA.\n");
            break;
        case 3:
            printf("Conspiracy Theory #3: Elvis is still alive and living in hiding.\n");
            break;
        case 4:
            printf("Conspiracy Theory #4: The Earth is flat and the government is hiding the truth.\n");
            break;
    }

    // Random number to pick the level of evidence
    int evidence = rand() % 5 + 1;
    switch (evidence) {
        case 1:
            printf("Evidence: %d pieces of circumstantial evidence.\n", evidence);
            break;
        case 2:
            printf("Evidence: %d pieces of evidence that are easily dismissed by the mainstream media.\n", evidence);
            break;
        case 3:
            printf("Evidence: %d pieces of evidence that are too crazy to be true, but make you go hmmm.\n", evidence);
            break;
        case 4:
            printf("Evidence: %d pieces of evidence that are solid, but also easily refuted by the government.\n", evidence);
            break;
        case 5:
            printf("Evidence: %d pieces of evidence that cannot be refuted and will leave you questioning everything.\n", evidence);
            break;
    }

    // Random number to pick the level of danger
    int danger = rand() % 3 + 1;
    switch (danger) {
        case 1:
            printf("Danger Level: %d out of 10, not a big deal.\n", danger);
            break;
        case 2:
            printf("Danger Level: %d out of 10, you should be concerned.\n", danger);
            break;
        case 3:
            printf("Danger Level: %d out of 10, this is a serious threat to humanity.\n", danger);
            break;
    }

    // Random number to pick the level of ridicule
    int ridicule = rand() % 2 + 1;
    switch (ridicule) {
        case 1:
            printf("Ridicule Level: %d out of 10, people will laugh at you for believing this.\n", ridicule);
            break;
        case 2:
            printf("Ridicule Level: %d out of 10, people will think you're crazy for believing this.\n", ridicule);
            break;
    }
}

int main() {
    generateConspiracyTheory();
    return 0;
}