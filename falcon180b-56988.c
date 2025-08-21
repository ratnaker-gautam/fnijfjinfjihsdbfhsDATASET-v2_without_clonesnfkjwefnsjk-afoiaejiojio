//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    char inputText[1000000];
    char *token;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    printf("Enter text to count words:\n");
    fgets(inputText, sizeof(inputText), stdin);

    // Remove newline character at the end
    inputText[strcspn(inputText, "\n")] = '\0';

    // Tokenize input text
    token = strtok(inputText, ",.!?;:\"'()[]{}<>");
    while (token!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Maximum number of words reached.\n");
            return 1;
        }

        // Convert token to lowercase
        for (i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }

        // Check if token is already in wordCounts array
        int found = 0;
        for (i = 0; i < numWords; i++) {
            if (strcmp(wordCounts[i].word, token) == 0) {
                wordCounts[i].count++;
                found = 1;
                break;
            }
        }

        // Add new word to wordCounts array if not found
        if (!found) {
            strcpy(wordCounts[numWords].word, token);
            wordCounts[numWords].count = 1;
            numWords++;
        }

        token = strtok(NULL, ",.!?;:\"'()[]{}<>");
    }

    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}