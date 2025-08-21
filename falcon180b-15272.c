//Falcon-180B DATASET v1.0 Category: Educational ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 100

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

    // Prompt user for input
    printf("Enter a string: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Tokenize input string into words
    word = strtok(input, " ");
    while (word!= NULL) {
        // Convert word to lowercase
        for (i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }

        // Check if word is already in array
        int found = 0;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        // Add new word to array if not found
        if (!found) {
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
        }

        word = strtok(NULL, " ");
    }

    // Print word counts
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}