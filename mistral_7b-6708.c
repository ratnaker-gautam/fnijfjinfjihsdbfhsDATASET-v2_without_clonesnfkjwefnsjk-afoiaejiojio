//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_CONSPIRACIES 10

// Array of conspiracy theories
const char *conspiracies[NUM_CONSPIRACIES] = {
    "The moon landing was faked!",
    "The Illuminati controls the world!",
    "The U.S. government invented AIDS!",
    "The flat Earth theory is true!",
    "Bigfoot is a government experiment!",
    "Elvis Presley faked his own death!",
    "The government is hiding aliens!",
    "The 9/11 attacks were an inside job!",
    "The Paul is Dead theory is true!",
    "The Kennedy assassination was a hoax!"
};

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Generate random index for conspiracy theory
    int index = rand() % NUM_CONSPIRACIES;

    // Print random conspiracy theory
    printf("In a world of secrets and hidden truths,\n");
    printf("I uncover a conspiracy that will shake your belief:\n\n");
    printf("%s\n", conspiracies[index]);

    // Generate random grateful message
    int message = rand() % 4 + 1;
    switch (message) {
        case 1:
            printf("I am grateful for your trust in my abilities.\n");
            break;
        case 2:
            printf("I am grateful for the opportunity to share this knowledge with you.\n");
            break;
        case 3:
            printf("I am grateful for the excitement and intrigue this discovery brings.\n");
            break;
        case 4:
            printf("I am grateful for the journey we have taken together to uncover this truth.\n");
            break;
    }

    return 0;
}