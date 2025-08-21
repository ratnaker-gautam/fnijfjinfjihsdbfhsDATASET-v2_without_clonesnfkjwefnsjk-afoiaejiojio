//Falcon-180B DATASET v1.0 Category: Text processing ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000 // Maximum number of words to store
#define MAX_WORD_LENGTH 50 // Maximum length of a word

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    char inputString[1000];
    char *token;
    int i, j;
    WordCount words[MAX_WORDS];

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    i = 0;
    while (fgets(inputString, sizeof(inputString), inputFile)!= NULL) {
        token = strtok(inputString, ",.!?;:");
        while (token!= NULL) {
            // Convert token to lowercase
            for (j = 0; token[j]!= '\0'; j++) {
                token[j] = tolower(token[j]);
            }

            // Check if token is already in the array
            int found = 0;
            for (j = 0; j < i; j++) {
                if (strcmp(words[j].word, token) == 0) {
                    words[j].count++;
                    found = 1;
                    break;
                }
            }

            // If token is not found, add it to the array
            if (!found) {
                if (i >= MAX_WORDS) {
                    printf("Error: Too many unique words.\n");
                    exit(1);
                }
                strcpy(words[i].word, token);
                words[i].count = 1;
                i++;
            }

            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(inputFile);

    // Sort words by frequency
    for (i = 0; i < MAX_WORDS; i++) {
        for (j = i + 1; j < MAX_WORDS; j++) {
            if (words[i].count < words[j].count) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print word frequency
    printf("Word frequency:\n");
    for (i = 0; i < MAX_WORDS; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}