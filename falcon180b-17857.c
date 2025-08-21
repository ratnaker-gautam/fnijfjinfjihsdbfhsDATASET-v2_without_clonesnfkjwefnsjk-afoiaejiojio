//Falcon-180B DATASET v1.0 Category: Educational ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    struct WordFrequency *wordFrequencies[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.!?;:");

        while (token!= NULL) {
            int wordLength = strlen(token);

            if (wordLength > MAX_WORD_LENGTH) {
                printf("Warning: Word \"%s\" is too long and will be truncated.\n", token);
                wordLength = MAX_WORD_LENGTH;
            }

            strncpy(word, token, wordLength);
            word[wordLength] = '\0';

            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(wordFrequencies[i]->word, word) == 0) {
                    wordFrequencies[i]->frequency++;
                    break;
                }
            }

            if (i == numWords) {
                wordFrequencies[numWords] = malloc(sizeof(struct WordFrequency));
                strncpy(wordFrequencies[numWords]->word, word, wordLength);
                wordFrequencies[numWords]->word[wordLength] = '\0';
                wordFrequencies[numWords]->frequency = 1;
                numWords++;
            }

            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(inputFile);

    qsort(wordFrequencies, numWords, sizeof(struct WordFrequency *), compareWords);

    printf("Word frequencies:\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i]->word, wordFrequencies[i]->frequency);
    }

    for (int i = 0; i < numWords; i++) {
        free(wordFrequencies[i]);
    }

    return 0;
}