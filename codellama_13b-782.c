//Code Llama-13B DATASET v1.0 Category: Spell checking ; Style: complete
// C Spell Checking Example Program

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LEN 20
#define MAX_WORD_COUNT 100

int main() {
    char word[MAX_WORD_LEN];
    char wordList[MAX_WORD_COUNT][MAX_WORD_LEN];
    int wordCount = 0;
    int i, j;

    // Read words from standard input
    while (fgets(word, MAX_WORD_LEN, stdin) != NULL) {
        // Remove trailing newline character
        word[strcspn(word, "\n")] = '\0';

        // Check if word is already in list
        for (i = 0; i < wordCount; i++) {
            if (strcmp(word, wordList[i]) == 0) {
                break;
            }
        }

        // If word is not already in list, add it
        if (i == wordCount) {
            strcpy(wordList[wordCount], word);
            wordCount++;
        }
    }

    // Check spelling of words
    for (i = 0; i < wordCount; i++) {
        int correct = 1;
        for (j = 0; j < strlen(wordList[i]); j++) {
            if (wordList[i][j] == '\n') {
                break;
            }
            if (!isalpha(wordList[i][j])) {
                correct = 0;
                break;
            }
        }
        if (correct) {
            printf("The word '%s' is spelled correctly.\n", wordList[i]);
        } else {
            printf("The word '%s' is misspelled.\n", wordList[i]);
        }
    }

    return 0;
}