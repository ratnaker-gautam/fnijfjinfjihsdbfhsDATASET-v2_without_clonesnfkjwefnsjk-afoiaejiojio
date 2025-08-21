//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

// Struct to hold conspiracy theory elements
typedef struct {
    char *topic;
    char *culprit;
    char *method;
    char *consequence;
} ConspiracyTheory;

// Function to initialize conspiracy theories
void initializeTheories(ConspiracyTheory theories[]) {
    theories[0].topic = "the moon landing";
    theories[0].culprit = "NASA";
    theories[0].method = "faked footage";
    theories[0].consequence = "to win the space race against Russia";

    theories[1].topic = "birds";
    theories[1].culprit = "the government";
    theories[1].method = "spying on citizens";
    theories[1].consequence = "to control the population.";

    theories[2].topic = "global warming";
    theories[2].culprit = "big oil companies";
    theories[2].method = "manipulating climate data";
    theories[2].consequence = "to increase profit margins.";

    theories[3].topic = "vaccines";
    theories[3].culprit = "pharmaceutical companies";
    theories[3].method = "creating diseases";
    theories[3].consequence = "to sell more medication.";

    theories[4].topic = "COVID-19";
    theories[4].culprit = "secret societies";
    theories[4].method = "releasing a pathogen";
    theories[4].consequence = "to establish a new world order.";

    theories[5].topic = "Elvis Presley";
    theories[5].culprit = "the music industry";
    theories[5].method = "faking his death";
    theories[5].consequence = "to keep the legend alive and lucrative.";

    theories[6].topic = "aliens";
    theories[6].culprit = "the US government";
    theories[6].method = "covering up evidence";
    theories[6].consequence = "to maintain control over technology.";

    theories[7].topic = "time travel";
    theories[7].culprit = "the scientific community";
    theories[7].method = "hiding discoveries";
    theories[7].consequence = "to prevent paradoxes.";

    theories[8].topic = "tinfoil hats";
    theories[8].culprit = "the fashion industry";
    theories[8].method = "designing products";
    theories[8].consequence = "to distract from the real mind control.";

    theories[9].topic = "the Bermuda Triangle";
    theories[9].culprit = "ancient civilization spirits";
    theories[9].method = "sinking ships";
    theories[9].consequence = "to protect their hidden treasures.";
}

// Function to generate a random conspiracy theory
void generateRandomTheory(ConspiracyTheory theories[]) {
    srand(time(0));
    int index = rand() % MAX_THEORIES;

    printf("🤔 Conspiracy Theory of the Day! 🤔\n");
    printf("Topic: %s\n", theories[index].topic);
    printf("Culprit: %s\n", theories[index].culprit);
    printf("Method: %s\n", theories[index].method);
    printf("Consequence: %s\n\n", theories[index].consequence);
}

int main() {
    ConspiracyTheory theories[MAX_THEORIES];
    initializeTheories(theories);

    char userChoice[MAX_LENGTH];

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Type 'generate' to receive a new conspiracy theory or 'quit' to exit.\n");

    while (1) {
        printf("Your choice: ");
        fgets(userChoice, MAX_LENGTH, stdin);
        userChoice[strcspn(userChoice, "\n")] = 0; // Remove newline character

        if (strcmp(userChoice, "generate") == 0) {
            generateRandomTheory(theories);
        } else if (strcmp(userChoice, "quit") == 0) {
            printf("Thank you for visiting! Remember, the truth is out there! 🌌\n");
            break;
        } else {
            printf("Invalid choice! Please type 'generate' or 'quit'.\n");
        }
    }

    return 0;
}