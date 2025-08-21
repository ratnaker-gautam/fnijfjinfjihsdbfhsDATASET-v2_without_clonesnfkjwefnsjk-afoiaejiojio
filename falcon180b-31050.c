//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LEN];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read input file and count word frequencies
    while (fgets(line, MAX_WORD_LEN, inputFile)!= NULL) {
        int wordLen = strlen(line);
        for (i = 0; i < wordLen; i++) {
            if (isalpha(line[i])) {
                line[i] = tolower(line[i]);
            } else {
                line[i] = '\0';
            }
        }
        if (line[0]!= '\0') {
            numWords++;
        }
        if (numWords < MAX_WORDS) {
            strcpy(words[numWords].word, line);
            words[numWords].count = 1;
        } else {
            printf("Error: Maximum number of words (%d) reached.\n", MAX_WORDS);
            exit(1);
        }
    }

    // Close input file
    fclose(inputFile);

    // Sort words by frequency
    for (i = 0; i < numWords - 1; i++) {
        int j;
        for (j = i + 1; j < numWords; j++) {
            if (words[j].count > words[i].count) {
                WordFrequency temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print word frequencies
    printf("Word frequencies:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Free memory
    for (i = 0; i < numWords; i++) {
        free(words[i].word);
    }
    free(words);

    return 0;
}