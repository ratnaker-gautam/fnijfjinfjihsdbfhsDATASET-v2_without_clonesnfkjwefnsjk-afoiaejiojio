//Falcon-180B DATASET v1.0 Category: Text processing ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

void printWords(WordFrequency *wordArray, int numWords) {
    qsort(wordArray, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordArray[i].word, wordArray[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordFrequency wordArray[MAX_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, " ");

        while (token!= NULL) {
            int wordIndex = 0;

            for (int i = 0; i < wordCount; i++) {
                if (strcmp(token, wordArray[i].word) == 0) {
                    wordArray[i].count++;
                    wordIndex = i;
                    break;
                }
            }

            if (wordIndex == 0) {
                strncpy(wordArray[wordCount].word, token, MAX_WORD_LENGTH);
                wordArray[wordCount].count = 1;
                wordCount++;
            }

            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printWords(wordArray, wordCount);

    return 0;
}