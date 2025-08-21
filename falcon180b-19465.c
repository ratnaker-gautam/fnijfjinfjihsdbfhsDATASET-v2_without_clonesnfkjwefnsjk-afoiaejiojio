//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    char input[MAX_WORD_LENGTH];
    char *word;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Initialize all word counts to 0
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    // Read input file
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Count words
    while (fscanf(inputFile, "%s", input)!= EOF) {
        // Convert to lowercase
        for (i = 0; i < strlen(input); i++) {
            input[i] = tolower(input[i]);
        }

        // Check if word is already in hash table
        word = strtok(input, " ");
        while (word!= NULL) {
            int j;
            for (j = 0; j < numWords; j++) {
                if (strcmp(word, words[j].word) == 0) {
                    // Word is already in hash table
                    words[j].count++;
                    break;
                }
            }
            if (j == numWords) {
                // Word is not in hash table
                if (numWords == MAX_WORDS) {
                    printf("Error: Hash table is full.\n");
                    exit(1);
                }
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, " ");
        }
    }

    // Print word counts
    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(inputFile);

    return 0;
}