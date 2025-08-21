//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        int lineLength = strlen(line);
        if (lineLength > 0 && line[lineLength - 1] == '\n') {
            line[lineLength - 1] = '\0';
        }

        char* words[MAX_WORDS];
        int numWords = 0;
        char* word = strtok(line, " \t\r\n\f\v,.?!;:");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Too many words in line.\n");
                break;
            }

            int wordLength = strlen(word);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Word is too long.\n");
                break;
            }

            strcpy(words[numWords], word);
            numWords++;

            word = strtok(NULL, " \t\r\n\f\v,.?!;:");
        }

        qsort(words, numWords, sizeof(char*), compareWords);

        for (int i = 0; i < numWords; i++) {
            printf("%s: %d\n", words[i], 1);
        }

        for (int i = 0; i < numWords; i++) {
            free(words[i]);
        }
    }

    fclose(inputFile);

    return 0;
}