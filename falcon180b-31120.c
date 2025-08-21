//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 100
#define MAX_CONSPIRACY_WORDS 20
#define MAX_CONSPIRACY_THEORIES 50

typedef struct {
    char name[MAX_CONSPIRACY_LENGTH];
    char description[MAX_CONSPIRACY_LENGTH];
} ConspiracyTheory;

void generateRandomConspiracyTheory(ConspiracyTheory *theory) {
    srand(time(NULL));
    int numWords = rand() % MAX_CONSPIRACY_WORDS + 1;
    int i;

    for (i = 0; i < numWords; i++) {
        char word[MAX_CONSPIRACY_LENGTH];
        sprintf(word, "word%d", i);
        strcat(theory->name, word);
        strcat(theory->name, " ");
    }

    theory->name[strlen(theory->name) - 1] = '\0';

    sprintf(theory->description, "A secretive group known as %s is believed to be behind numerous world events, including ", theory->name);
    int numEvents = rand() % MAX_CONSPIRACY_THEORIES + 1;

    for (i = 0; i < numEvents; i++) {
        char event[MAX_CONSPIRACY_LENGTH];
        sprintf(event, "event%d", i);
        strcat(theory->description, event);

        if (i!= numEvents - 1) {
            strcat(theory->description, ", ");
        }
    }

    theory->description[strlen(theory->description) - 2] = '\0';
    theory->description[strlen(theory->description) - 1] = '.';
}

int main() {
    ConspiracyTheory theory;

    generateRandomConspiracyTheory(&theory);

    printf("Name: %s\n", theory.name);
    printf("Description: %s\n", theory.description);

    return 0;
}