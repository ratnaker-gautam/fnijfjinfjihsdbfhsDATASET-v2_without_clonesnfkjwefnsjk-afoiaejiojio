//GPT-4o-mini DATASET v1.0 Category: Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TRY 5
#define MAX_HINT 3
#define SECRET_LENGTH 10

// Function prototypes
void clearScreen();
void printWelcome();
void printInstructions();
bool checkGuess(const char* secretCode, const char* userGuess);
void giveHint(const char* secretCode);
void hangInThere();

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Secret code initialization
    char* secretCodes[] = {"PARANOID", "OBSESSIVE", "SUSPICIOUS", "CYNICAL", "NEUROTIC"};
    char secretCode[SECRET_LENGTH];
    strcpy(secretCode, secretCodes[rand() % (sizeof(secretCodes) / sizeof(secretCodes[0]))]);

    // Variable initialization
    char userGuess[SECRET_LENGTH];
    int attempts = 0;
    bool guessed = false;

    // Start the game
    clearScreen();
    printWelcome();
    printInstructions();

    while (attempts < MAX_TRY && !guessed) {
        printf("Attempt %d: Enter your guess: ", attempts + 1);
        fgets(userGuess, sizeof(userGuess), stdin);
        userGuess[strcspn(userGuess, "\n")] = 0; // Remove newline character

        // Check if the guess is correct
        guessed = checkGuess(secretCode, userGuess);
        if(guessed) {
            printf("Congratulations! You've guessed the secret code: %s\n", secretCode);
        } else {
            printf("Wrong guess, try again!\n");
            attempts++;
            if (attempts == MAX_HINT) {
                giveHint(secretCode);
            }
        }
    }

    if (!guessed) {
        hangInThere();
        printf("The secret code was: %s\n", secretCode);
    }

    return 0;
}

void clearScreen() {
    // Function to clear the console screen
    printf("\033[H\033[J"); // ANSI escape codes
}

void printWelcome() {
    printf("Welcome to the Paranoid Code Guessing Game!\n");
}

void printInstructions() {
    printf("Instructions: Guess the secret code! You have up to %d attempts.\n", MAX_TRY);
    printf("You will receive a hint after %d failed attempts.\n", MAX_HINT);
}

bool checkGuess(const char* secretCode, const char* userGuess) {
    // Function to check if the user's guess matches the secret code
    return strcasecmp(secretCode, userGuess) == 0;
}

void giveHint(const char* secretCode) {
    // Function to give a paranoid hint based on the secret code
    char hint[SECRET_LENGTH] = {0};
    for (int i = 0; i < strlen(secretCode); i++) {
        hint[i] = i % 2 == 0 ? secretCode[i] : '-';
    }
    printf("Hint: %s\n", hint);
}

void hangInThere() {
    // Function to emit last encouragement
    printf("Hang in there... The code is just a few guesses away!\n");
}