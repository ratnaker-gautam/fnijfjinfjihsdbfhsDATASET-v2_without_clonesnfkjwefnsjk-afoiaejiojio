//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORD_COUNT 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE* file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    int i, j;
    WordFrequency wordFrequencies[MAX_WORD_COUNT];

    for (i = 0; i < MAX_WORD_COUNT; i++) {
        wordFrequencies[i].count = 0;
    }

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, 1000, file)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                wordLength = 0;
                while (isalpha(line[i]) && wordLength < MAX_WORD_LENGTH) {
                    word[wordLength] = tolower(line[i]);
                    i++;
                    wordLength++;
                }
                word[wordLength] = '\0';

                for (j = 0; j < MAX_WORD_COUNT; j++) {
                    if (strcmp(wordFrequencies[j].word, word) == 0) {
                        wordFrequencies[j].count++;
                        break;
                    }
                }
            }
        }
    }

    fclose(file);

    qsort(wordFrequencies, MAX_WORD_COUNT, sizeof(WordFrequency), compareWords);

    printf("Word Frequency:\n");
    for (i = 0; i < MAX_WORD_COUNT; i++) {
        if (wordFrequencies[i].count > 0) {
            printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
        }
    }

    return 0;
}