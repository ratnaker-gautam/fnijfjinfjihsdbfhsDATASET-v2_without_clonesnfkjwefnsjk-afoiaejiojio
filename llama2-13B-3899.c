//LLAMA2-13B DATASET v1.0 Category: Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 256
#define MAX_GUESSES 10

// Function to generate a random name
void generate_name() {
    int len = rand() % 10 + 1;
    char name[len];
    for (int i = 0; i < len; i++) {
        name[i] = 'a' + (rand() % 26);
    }
    printf(" generated name: %s\n", name);
}

// Function to play a guessing game
void play_game() {
    char name[MAX_NAME_LEN];
    generate_name();
    int guesses = 0;
    int correct = 0;

    // Display the generated name
    printf("My name is: %s\n", name);

    // Get the player's guess
    printf("Guess my name: ");
    fgets(name, MAX_NAME_LEN, stdin);

    // Check if the guess is correct
    if (strcmp(name, name) == 0) {
        correct++;
        printf("Correct! My name is %s\n", name);
    } else {
        guesses++;
        printf("Incorrect. My name is %s\n", name);
    }

    // Display the game over message after 10 incorrect guesses
    if (guesses >= MAX_GUESSES) {
        printf("Game over! You guessed %d times, but only %d were correct.\n", guesses, correct);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Play the guessing game until the player correctly guesses the name
    while (1) {
        play_game();
        printf("Do you want to play again? (y/n): ");
        char response[2];
        fgets(response, 2, stdin);
        if (response[0] == 'n') {
            break;
        }
    }

    return 0;
}