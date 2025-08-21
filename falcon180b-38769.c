//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    int numWords = 0;
    int maxWordLength = 0;

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v,.?!:;\"'()[]{}<>");
        while (word!= NULL) {
            if (strlen(word) > maxWordLength) {
                maxWordLength = strlen(word);
            }
            numWords++;
            word = strtok(NULL, " \t\n\r\f\v,.?!:;\"'()[]{}<>");
        }
    }

    WordFrequency words[MAX_WORDS];
    int numUniqueWords = 0;

    rewind(inputFile);
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v,.?!:;\"'()[]{}<>");
        while (word!= NULL) {
            int i;
            for (i = 0; i < numUniqueWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numUniqueWords) {
                if (numUniqueWords == MAX_WORDS) {
                    printf("Error: too many unique words.\n");
                    fclose(inputFile);
                    return 1;
                }
                strcpy(words[numUniqueWords].word, word);
                words[numUniqueWords].count = 1;
                numUniqueWords++;
            }
            word = strtok(NULL, " \t\n\r\f\v,.?!:;\"'()[]{}<>");
        }
    }

    printf("Total words: %d\n", numWords);
    printf("Unique words: %d\n", numUniqueWords);
    printf("Maximum word length: %d\n", maxWordLength);

    for (int i = 0; i < numUniqueWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(inputFile);
    return 0;
}