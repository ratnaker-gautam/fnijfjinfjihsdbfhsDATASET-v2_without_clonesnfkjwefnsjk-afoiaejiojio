//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

bool compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;
    return strcmp(wordA->word, wordB->word) < 0;
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    char line[1024];
    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char* token = strtok(line, ",.!?;:\"'");
        while (token!= NULL) {
            int length = strlen(token);
            if (length > MAX_WORD_LENGTH) {
                length = MAX_WORD_LENGTH;
            }
            strncpy(words[numWords].word, token, length);
            words[numWords].word[length] = '\0';
            words[numWords].count = 1;
            numWords++;
            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    fclose(inputFile);
    return 0;
}