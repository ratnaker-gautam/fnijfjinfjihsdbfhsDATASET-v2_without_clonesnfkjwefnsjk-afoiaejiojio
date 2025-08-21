//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definition of constants and variables
#define MAGIC_NUMBER 42
#define MAX_GUESS 10
#define MIN_GUESS 1
#define GUESS_LIMIT 5
#define WIN_MESSAGE "You won! The secret number was: %d"
#define LOSE_MESSAGE "Better luck next time. The secret number was: %d"

// Function to generate a random number between MIN_GUESS and MAX_GUESS
int random_number() {
    return (rand() % (MAX_GUESS - MIN_GUESS)) + MIN_GUESS;
}

// Function to check if the user's guess is correct
int check_guess(int guess) {
    return (guess == MAGIC_NUMBER) ? 1 : 0;
}

// Function to print the game over message
void print_game_over(int guess) {
    if (guess == MAGIC_NUMBER) {
        printf(WIN_MESSAGE, MAGIC_NUMBER);
    } else {
        printf(LOSE_MESSAGE, MAGIC_NUMBER);
    }
}

int main() {
    // Initialize variables
    int guess = 0;
    int attempts = 0;

    // Print the game start message
    printf("Welcome to the magic number game!\n");
    printf("I am thinking of a number between 1 and 10, can you guess it?\n");

    // Loop until the user correctly guesses the number or exceeds the guess limit
    while (attempts < GUESS_LIMIT) {
        // Generate a random number
        int random_num = random_number();

        // Print the current guess and the random number
        printf("Your guess: %d, Random number: %d\n", guess, random_num);

        // Check if the user's guess is correct
        if (check_guess(guess)) {
            // Print the game over message and exit
            print_game_over(guess);
            break;
        }

        // Increment the attempts counter
        attempts++;

        // Update the guess
        guess = random_num;
    }

    // Print the final message
    printf("Game over! You guessed %d times.\n", attempts);

    return 0;
}