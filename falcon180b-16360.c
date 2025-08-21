//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[MAX_WORD_LEN];
    char output[MAX_WORD_LEN];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Initialize all word counts to zero
    for (i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }

    // Read input file
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }

    // Count words in input file
    while (fscanf(inputFile, "%s", input)!= EOF) {
        token = strtok(input, " ");
        while (token!= NULL) {
            i = 0;
            while (i < numWords && strcmp(words[i].word, token)!= 0) {
                i++;
            }
            if (i == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: too many unique words\n");
                    exit(1);
                }
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            } else {
                words[i].count++;
            }
            token = strtok(NULL, " ");
        }
    }
    fclose(inputFile);

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Translate words to alien language
    for (i = 0; i < numWords; i++) {
        sprintf(output, "%s:%d ", words[i].word, words[i].count);
        printf("%s", output);
    }

    return 0;
}