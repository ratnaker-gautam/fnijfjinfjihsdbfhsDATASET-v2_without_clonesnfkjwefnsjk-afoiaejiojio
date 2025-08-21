//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*) a;
    const WordFrequency* wordB = (const WordFrequency*) b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[100];
    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char* words[MAX_WORDS];
        int numWords = 0;

        char* word = strtok(line, " \t\n\r\f\v.,!?;:");
        while (word!= NULL && numWords < MAX_WORDS) {
            if (strlen(word) > MAX_WORD_LENGTH) {
                printf("Warning: Word '%s' is too long and will be truncated.\n", word);
                word[MAX_WORD_LENGTH - 1] = '\0';
            }

            words[numWords++] = word;

            word = strtok(NULL, " \t\n\r\f\v.,!?;:");
        }

        qsort(words, numWords, sizeof(char*), compareWords);

        for (int i = 0; i < numWords; i++) {
            printf("%s: %d\n", words[i], 1);
        }
    }

    fclose(inputFile);

    return 0;
}