//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: authentic
/*
 * Spam Detection System in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    char message[MAX_MESSAGE_LENGTH];
    WordCount wordCount[MAX_MESSAGE_LENGTH];
    int wordCountIndex = 0;
    int isSpam = 0;

    // Prompt user to enter a message
    printf("Enter a message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Tokenize the message into individual words
    char *token = strtok(message, " ");
    while (token != NULL) {
        // Check if the word is already in the word count array
        int wordFound = 0;
        for (int i = 0; i < wordCountIndex; i++) {
            if (strcmp(token, wordCount[i].word) == 0) {
                wordCount[i].count++;
                wordFound = 1;
                break;
            }
        }

        // If the word is not found, add it to the word count array
        if (!wordFound) {
            strcpy(wordCount[wordCountIndex].word, token);
            wordCount[wordCountIndex].count = 1;
            wordCountIndex++;
        }

        token = strtok(NULL, " ");
    }

    // Check if any word in the message has a count greater than 3
    for (int i = 0; i < wordCountIndex; i++) {
        if (wordCount[i].count > 3) {
            isSpam = 1;
            break;
        }
    }

    // Print the result
    if (isSpam) {
        printf("The message is likely spam.");
    } else {
        printf("The message is likely not spam.");
    }

    return 0;
}