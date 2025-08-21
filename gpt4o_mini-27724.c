//GPT-4o-mini DATASET v1.0 Category: Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GUESSES 7
#define WORD_COUNT 5
#define WORD_LENGTH 20

void selectRandomWord(char *word) {
    const char *words[WORD_COUNT] = {"programming", "computer", "language", "development", "software"};
    int randomIndex = rand() % WORD_COUNT; 
    strncpy(word, words[randomIndex], WORD_LENGTH);
    word[WORD_LENGTH - 1] = '\0';  // Ensure null-termination
}

void printCurrentState(char *word, char *guesses, int numTries) {
    int length = strlen(word);
    printf("Word: ");
    for (int i = 0; i < length; i++) {
        if (strchr(guesses, word[i])) {
            printf("%c ", word[i]);
        } else {
            printf("_ ");
        }
    }
    printf("\nAttempts left: %d\n", MAX_GUESSES - numTries);
    printf("Guessed letters: %s\n", guesses);
}

int checkWin(char *word, char *guesses) {
    for (int i = 0; i < strlen(word); i++) {
        if (!strchr(guesses, word[i])) {
            return 0;  // Not all letters guessed
        }
    }
    return 1;  // All letters guessed
}

int main() {
    char word[WORD_LENGTH];
    char guesses[26] = "";  // Store guessed letters
    char guess;
    int numTries = 0;
    
    srand(time(0));  // Seed the random number generator
    selectRandomWord(word);

    printf("Welcome to the Word Guessing Game!\n");
    printf("You have %d attempts to guess the word.\n", MAX_GUESSES);

    while (numTries < MAX_GUESSES) {
        printCurrentState(word, guesses, numTries);
        printf("Enter a letter to guess: ");
        scanf(" %c", &guess);
        
        // Check if the letter has already been guessed
        if (strchr(guesses, guess)) {
            printf("You've already guessed '%c'. Try again.\n", guess);
            continue;
        }

        // Add the guessed letter to the list
        guesses[strlen(guesses)] = guess;
        guesses[strlen(guesses) + 1] = '\0'; // Ensure string termination
        
        // Check if the guess is correct
        if (strchr(word, guess)) {
            printf("Good guess!\n");
        } else {
            printf("Wrong guess!\n");
            numTries++;
        }

        // Check for winning condition
        if (checkWin(word, guesses)) {
            printf("Congratulations! You've guessed the word: %s\n", word);
            break;
        }
    }
    
    if (numTries == MAX_GUESSES) {
        printf("Sorry, you've run out of attempts! The word was: %s\n", word);
    }

    return 0;
}