//Falcon2-11B DATASET v1.0 Category: Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL)); // Initialize random seed
    int number = rand() % 101; // Generate random number between 0 and 100
    char guess[5]; // Array to store user's guess
    int tries = 0; // Counter for number of guesses

    printf("Welcome to the Guessing Game!\n");
    printf("I'm thinking of a number between 0 and 100. Can you guess it?\n");

    // Ask for user's guess
    printf("Enter your guess (5 digits): ");
    fgets(guess, 5, stdin);

    // Convert string to integer
    int guess_num = atoi(guess);

    // Loop until the user guesses the number or runs out of tries
    while (guess_num!= number && tries < 5) {
        if (guess_num > number) {
            printf("Too high!\n");
        } else if (guess_num < number) {
            printf("Too low!\n");
        } else {
            printf("You guessed it!\n");
            break;
        }

        // Increment tries counter
        tries++;

        // Ask for another guess
        printf("Enter your guess (5 digits): ");
        fgets(guess, 5, stdin);

        // Convert string to integer
        guess_num = atoi(guess);
    }

    // Display final result
    if (guess_num!= number) {
        printf("Sorry, you ran out of tries. The number was %d.\n", number);
    } else {
        printf("Congratulations, you guessed it!\n");
    }

    return 0;
}