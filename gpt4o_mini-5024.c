//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 5
#define MAX_INPUT 1024
#define MAX_WORDS 100
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} WordFrequency;

void inputText(int playerNumber, char *buffer) {
    printf("Player %d, please enter your text (type 'exit' to finish):\n", playerNumber);
    fgets(buffer, MAX_INPUT, stdin);
    // Remove the trailing newline character
    buffer[strcspn(buffer, "\n")] = 0;
}

void updateWordFrequency(WordFrequency *wordFreqs, int *totalWords, char *text) {
    char *token = strtok(text, " ");
    while (token != NULL) {
        // Check if word already exists
        int found = 0;
        for (int i = 0; i < *totalWords; i++) {
            if (strcmp(wordFreqs[i].word, token) == 0) {
                wordFreqs[i].count++;
                found = 1;
                break;
            }
        }
        // If the word is not found, add it
        if (!found && *totalWords < MAX_WORDS) {
            strcpy(wordFreqs[*totalWords].word, token);
            wordFreqs[*totalWords].count = 1;
            (*totalWords)++;
        }
        token = strtok(NULL, " ");
    }
}

void displayWordFrequency(WordFrequency *wordFreqs, int totalWords) {
    printf("\n--- Word Frequency Count ---\n");
    for (int i = 0; i < totalWords; i++) {
        printf("Word: '%s' - Count: %d\n", wordFreqs[i].word, wordFreqs[i].count);
    }
}

int main() {
    WordFrequency wordFreqs[MAX_WORDS] = {0};
    int totalWords = 0;
    char inputBuffer[MAX_INPUT];
    int playerCount = 0;

    printf("Welcome to the Multiplayer Word Frequency Counter!\n");
    printf("You can have up to %d players.\n", MAX_PLAYERS);
    
    // Get player inputs until they type 'exit'
    while (playerCount < MAX_PLAYERS) {
        inputText(playerCount + 1, inputBuffer);

        // Check for exit command
        if (strcmp(inputBuffer, "exit") == 0) {
            break;
        }

        updateWordFrequency(wordFreqs, &totalWords, inputBuffer);
        playerCount++;
    }

    // Display the results
    displayWordFrequency(wordFreqs, totalWords);
    
    return 0;
}