//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 30

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

bool compare(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;

    return wordA->frequency > wordB->frequency;
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int wordLength = 0;
        int i = 0;

        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                word[wordLength++] = tolower(line[i]);
            }

            if (wordLength >= MAX_WORD_LENGTH) {
                break;
            }

            i++;
        }

        word[wordLength] = '\0';

        for (int j = 0; j < numWords; j++) {
            if (strcmp(wordFrequencies[j].word, word) == 0) {
                wordFrequencies[j].frequency++;
                break;
            }
        }

        if (numWords >= MAX_WORDS) {
            break;
        }

        strcpy(wordFrequencies[numWords].word, word);
        wordFrequencies[numWords].frequency = 1;
        numWords++;
    }

    fclose(file);

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compare);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    return 0;
}