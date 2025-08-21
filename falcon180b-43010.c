//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000 // maximum number of words in the dictionary
#define MAX_WORD_LENGTH 20 // maximum length of a word

typedef struct {
    char* word;
    int frequency;
} WordFrequency;

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH + 1];
    char word[MAX_WORD_LENGTH + 1];
    int numWords = 0;
    int wordCounts[MAX_WORDS] = {0}; // initialize all word counts to zero

    // read in words from input file
    while (fgets(line, MAX_WORD_LENGTH + 1, inputFile)!= NULL) {
        int i = 0;
        while (line[i]!= '\n' && line[i]!= '\0') {
            if (isalpha(line[i])) {
                strncpy(word, &line[i], MAX_WORD_LENGTH);
                word[MAX_WORD_LENGTH] = '\0'; // ensure null terminator
                if (strlen(word) > 0) {
                    numWords++;
                }
            }
            i++;
        }
    }

    // close input file
    fclose(inputFile);

    // sort words in alphabetical order
    WordFrequency wordFreqs[MAX_WORDS];
    for (int i = 0; i < numWords; i++) {
        strcpy(wordFreqs[i].word, "");
        wordFreqs[i].frequency = 0;
    }
    for (int i = 0; i < numWords; i++) {
        int j = 0;
        while (strcmp(wordFreqs[j].word, "")!= 0) {
            j++;
        }
        strcpy(wordFreqs[j].word, wordCounts[i]);
        wordFreqs[j].frequency = wordCounts[i];
        wordCounts[i] = 0;
    }

    // print word frequencies
    printf("Word Frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        if (strcmp(wordFreqs[i].word, "")!= 0) {
            printf("%s: %d\n", wordFreqs[i].word, wordFreqs[i].frequency);
        }
    }

    return 0;
}