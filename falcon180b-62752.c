//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS_PER_CONSPIRACY 10
#define MAX_WORD_LENGTH 20

typedef struct {
    char words[MAX_WORDS_PER_CONSPIRACY][MAX_WORD_LENGTH];
    int numWords;
} Conspiracy;

void generateRandomConspiracy(Conspiracy *conspiracy) {
    srand(time(NULL));

    conspiracy->numWords = rand() % MAX_WORDS_PER_CONSPIRACY + 1;

    for (int i = 0; i < conspiracy->numWords; i++) {
        int wordLength = rand() % MAX_WORD_LENGTH + 1;
        char word[MAX_WORD_LENGTH];

        for (int j = 0; j < wordLength; j++) {
            word[j] = rand() % 26 + 'a';
        }

        strcpy(conspiracy->words[i], word);
    }
}

int main() {
    Conspiracy conspiracies[MAX_CONSPIRACIES];

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generateRandomConspiracy(&conspiracies[i]);
    }

    printf("Random Conspiracies:\n");

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        printf("Conspiracy %d:\n", i + 1);

        for (int j = 0; j < conspiracies[i].numWords; j++) {
            printf("- %s\n", conspiracies[i].words[j]);
        }

        printf("\n");
    }

    return 0;
}