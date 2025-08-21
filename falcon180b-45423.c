//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000
#define MAX_FILE_SIZE 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = a;
    const WordFrequency* wordB = b;

    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char* argv[]) {
    FILE* inputFile;
    char line[MAX_FILE_SIZE];
    char word[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int wordIndex = 0;

    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");

    if (inputFile == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_FILE_SIZE, inputFile)!= NULL) {
        char* token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            int i = 0;

            while (token[i]!= '\0' && isalnum(token[i])) {
                if (isalpha(token[i])) {
                    word[i] = tolower(token[i]);
                } else {
                    word[i] = token[i];
                }
                i++;
            }

            word[i] = '\0';

            for (int j = 0; j < numWords; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].count++;
                    break;
                }
            }

            if (numWords >= MAX_WORDS) {
                printf("Too many words.\n");
                fclose(inputFile);
                return 1;
            }

            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
        }

        token = strtok(NULL, ",.?!;:");
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}