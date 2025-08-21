//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOCABULARY_SIZE 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    if (wordA->frequency > wordB->frequency) {
        return -1;
    } else if (wordA->frequency < wordB->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *inputFile;
    char line[100];
    int vocabularySize = 0;
    char vocabulary[MAX_VOCABULARY_SIZE][MAX_WORD_LENGTH];
    int wordCounts[MAX_VOCABULARY_SIZE];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: could not open input file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            int found = 0;

            for (int i = 0; i < vocabularySize; i++) {
                if (strcmp(word, vocabulary[i]) == 0) {
                    wordCounts[i]++;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                if (vocabularySize >= MAX_VOCABULARY_SIZE) {
                    printf("Error: vocabulary is full\n");
                    exit(1);
                }

                strcpy(vocabulary[vocabularySize], word);
                wordCounts[vocabularySize] = 1;
                vocabularySize++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(vocabulary, vocabularySize, sizeof(char *), compareWords);

    for (int i = 0; i < vocabularySize; i++) {
        printf("%s: %d\n", vocabulary[i], wordCounts[i]);
    }

    return 0;
}