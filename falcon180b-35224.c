//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *inputFile;
    char ch;
    int i = 0;
    int wordCount = 0;
    WordFrequency words[MAX_WORDS];

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Initialize all word frequencies to zero
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    // Read input file and count word frequencies
    while ((ch = fgetc(inputFile))!= EOF) {
        if (isalpha(ch)) {
            ungetc(ch, inputFile);
            fscanf(inputFile, "%s", words[wordCount].word);
            words[wordCount].count++;
            wordCount++;
        }
    }

    // Print word frequencies
    printf("Word frequencies:\n");
    for (i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(inputFile);

    return 0;
}