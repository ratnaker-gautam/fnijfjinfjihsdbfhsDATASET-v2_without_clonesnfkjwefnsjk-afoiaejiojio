//GPT-4o-mini DATASET v1.0 Category: Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void displayInstructions() {
    printf("Welcome to 'Guess the Number' Game!\n");
    printf("I have selected a number between 1 and 100.\n");
    printf("Try to guess it!\n");
    printf("You can type 'exit' to quit the game at any time.\n");
    printf("Let's begin!\n\n");
}

int main() {
    int numberToGuess, guess, attempts = 0;
    char input[10];
    
    // Seed the random number generator
    srand(time(0));
    numberToGuess = rand() % 100 + 1;  // Generate number between 1 and 100

    displayInstructions();

    while (1) {
        printf("Enter your guess (1-100): ");
        
        // Get user input
        if (fgets(input, sizeof(input), stdin) != NULL) {
            // Check if the input is "exit"
            if (strncmp(input, "exit", 4) == 0) {
                printf("Thank you for playing! Goodbye!\n");
                break;
            }

            // Convert input to an integer
            guess = atoi(input);
            attempts++;

            // Check if the guess is within the valid range
            if (guess < 1 || guess > 100) {
                printf("Please enter a number between 1 and 100.\n");
                continue;
            }

            // Give feedback
            if (guess < numberToGuess) {
                printf("Too low! Try again.\n");
            } else if (guess > numberToGuess) {
                printf("Too high! Try again.\n");
            } else {
                printf("Congratulations! You guessed the number %d in %d attempts!\n", numberToGuess, attempts);
                break;
            }
        } else {
            printf("Invalid input. Please enter a number or type 'exit' to quit.\n");
        }
    }

    return 0;
}