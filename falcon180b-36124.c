//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char *name;
    char *description;
} ConspiracyTheory;

ConspiracyTheory theories[MAX_CONSPIRACIES];

void generateTheory(int index) {
    int numWords = rand() % (MAX_WORDS - 2) + 2;
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int i;

    for (i = 0; i < numWords; i++) {
        int wordLength = rand() % MAX_WORD_LENGTH + 1;
        char c;
        int j;

        for (j = 0; j < wordLength; j++) {
            c = rand() % 26 + 'a';
            words[i][j] = c;
        }

        words[i][j] = '\0';
    }

    char theoryName[MAX_WORD_LENGTH];
    char theoryDescription[MAX_WORD_LENGTH * 3];

    strcpy(theoryName, words[0]);
    strcpy(theoryDescription, words[1]);

    int k;

    for (k = 2; k < numWords; k++) {
        int descriptionLength = strlen(theoryDescription);
        int wordLength = strlen(words[k]);

        if (descriptionLength + wordLength + 2 >= MAX_WORD_LENGTH * 3) {
            break;
        }

        strcat(theoryDescription, " ");
        strcat(theoryDescription, words[k]);
    }

    theories[index].name = strdup(theoryName);
    theories[index].description = strdup(theoryDescription);
}

int main() {
    srand(time(NULL));

    int i;

    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        generateTheory(i);
    }

    int numTheories = rand() % MAX_CONSPIRACIES + 1;

    printf("Random Conspiracy Theories:\n");

    for (i = 0; i < numTheories; i++) {
        printf("Theory %d:\n", i + 1);
        printf("Name: %s\n", theories[i].name);
        printf("Description: %s\n\n", theories[i].description);
    }

    return 0;
}