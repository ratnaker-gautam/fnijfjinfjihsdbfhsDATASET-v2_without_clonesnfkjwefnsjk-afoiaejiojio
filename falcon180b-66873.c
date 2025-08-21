//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

int main() {
    char input[1000];
    char* token;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i, j;
    FILE* outputFile;

    // Get input from user
    printf("Enter some text to translate:\n");
    fgets(input, sizeof(input), stdin);

    // Tokenize input
    token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        // Check if word is already in array
        for (i = 0; i < numWords; i++) {
            if (strcmp(token, words[i].word) == 0) {
                // Word already exists, increment count
                words[i].count++;
                break;
            }
        }
        // Word does not exist, add it to array
        if (i == numWords) {
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
        }
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }
        token = strtok(NULL, ",.?!;:");
    }

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Output translation to file
    outputFile = fopen("translation.txt", "w");
    if (outputFile == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }
    for (i = 0; i < numWords; i++) {
        fprintf(outputFile, "%s %d\n", words[i].word, words[i].count);
    }
    fclose(outputFile);

    return 0;
}