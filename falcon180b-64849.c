//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char** argv) {
    FILE* inputFile;
    char buffer[1024];
    char* token;
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    if(argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");

    if(inputFile == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while(fgets(buffer, sizeof(buffer), inputFile)!= NULL) {
        token = strtok(buffer, ",.!?;:\"'`-");

        while(token!= NULL) {
            int wordLength = strlen(token);

            if(wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }

            if(numWords >= MAX_WORDS) {
                printf("Maximum number of words (%d) reached.\n", MAX_WORDS);
                break;
            }

            token = strtok(NULL, ",.!?;:\"'`-");
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for(int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}