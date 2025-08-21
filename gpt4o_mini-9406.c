//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 100
#define MAX_LENGTH 256

// Function to generate a random index
int getRandomIndex(int max) {
    return rand() % max;
}

// Function to concatenate string with proper memory management
void concatenateStrings(char *dest, const char *src1, const char *src2, const char *src3) {
    strcpy(dest, src1);
    strcat(dest, src2);
    strcat(dest, src3);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Lists of parts of conspiracy theories
    const char *prefixes[] = {
        "You won't believe this, but",
        "There is a theory that",
        "Some say that",
        "Conspiracy experts reveal that",
        "It's widely believed that"
    };

    const char *entities[] = {
        "aliens",
        "the government",
        "big Pharma",
        "celebrities",
        "secret organizations"
    };

    const char *actions[] = {
        "are controlling our minds",
        "have made contact with us",
        "are hiding the truth about climate change",
        "are responsible for the pandemic",
        "are manipulating global economies"
    };

    const char *conclusions[] = {
        "to prevent us from discovering their real intentions.",
        "because they want to keep humanity in the dark.",
        "in order to maintain their power.",
        "so that we will not rebel.",
        "while they execute their master plan."
    };

    // Generate random conspiracy theories
    char theories[MAX_THEORIES][MAX_LENGTH];
    for (int i = 0; i < MAX_THEORIES; i++) {
        int prefixIndex = getRandomIndex(sizeof(prefixes) / sizeof(prefixes[0]));
        int entityIndex = getRandomIndex(sizeof(entities) / sizeof(entities[0]));
        int actionIndex = getRandomIndex(sizeof(actions) / sizeof(actions[0]));
        int conclusionIndex = getRandomIndex(sizeof(conclusions) / sizeof(conclusions[0]));

        // Combine the selected phrases into a conspiracy theory
        char theory[MAX_LENGTH];
        concatenateStrings(theory, prefixes[prefixIndex], " ", actions[actionIndex]);
        strcat(theory, " ");
        strcat(theory, entities[entityIndex]);
        strcat(theory, " ");
        strcat(theory, conclusions[conclusionIndex]);

        // Store the generated theory
        strncpy(theories[i], theory, MAX_LENGTH);
    }

    // Print the generated conspiracy theories
    printf("Here are some random conspiracy theories for you:\n\n");
    for (int i = 0; i < MAX_THEORIES; i++) {
        printf("%d. %s\n", i + 1, theories[i]);
    }

    return 0;
}