//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 100
#define MIN_GUESS 3

// Define game variables
int guesses = 0;
int correct = 0;
int secret_word[MAX_LENGTH];
char guess[MAX_LENGTH];

// Function to generate a secret word
void generate_secret_word() {
    int i;
    for (i = 0; i < MAX_LENGTH; i++) {
        secret_word[i] = 'a' + (rand() % 26);
    }
}

// Function to check if a guess is correct
int check_guess(char guess[]) {
    int i;
    for (i = 0; i < MAX_LENGTH; i++) {
        if (guess[i] != secret_word[i]) {
            return 0;
        }
    }
    return 1;
}

// Function to display the game board
void display_board() {
    int i;
    printf("Welcome to Hangman Game\n");
    for (i = 0; i < MAX_LENGTH; i++) {
        printf("%c", secret_word[i]);
        if (i < guesses) {
            printf("_%c", guess[i]);
        }
        printf("\n");
    }
}

// Function to get a guess from the user
char get_guess() {
    char guess[MAX_LENGTH];
    printf("Enter a guess: ");
    fgets(guess, MAX_LENGTH, stdin);
    return guess[0];
}

// Main game loop
int main() {
    generate_secret_word();
    display_board();

    while (1) {
        guess[0] = get_guess();
        if (check_guess(guess)) {
            correct++;
            guesses++;
            display_board();
        } else {
            printf("Incorrect guess. You have %d guesses left\n", guesses - 1);
        }
    }

    return 0;
}