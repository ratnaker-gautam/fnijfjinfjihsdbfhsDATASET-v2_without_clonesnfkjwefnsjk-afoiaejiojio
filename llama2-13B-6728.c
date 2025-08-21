//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MIN_GUESS 3

// Function to generate a random word
void generate_word(char *word) {
    int i, j;
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        word[i] = 'a' + (rand() % 26);
    }
}

// Function to check if a guess is correct
int check_guess(char *word, char *guess) {
    int i, j;
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        if (word[i] != guess[i]) {
            return 0;
        }
    }
    return 1;
}

// Function to play the game
void play_game() {
    char word[MAX_WORD_LENGTH];
    char guess[MAX_WORD_LENGTH];

    // Generate a random word
    generate_word(word);

    // Print the word
    printf("Guess the word: ");
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        printf("%c", word[i]);
    }
    printf("\n");

    // Get a guess from the user
    printf("Your guess: ");
    fgets(guess, MAX_WORD_LENGTH, stdin);

    // Check if the guess is correct
    if (check_guess(word, guess)) {
        printf("Correct! The word was %s\n", word);
    } else {
        printf("Incorrect. The word was %s\n", word);
    }
}

int main() {
    srand(time(NULL));

    // Play the game until the user quits
    while (1) {
        play_game();
        printf("Do you want to play again? (y/n): ");
        char answer;
        scanf(" %c", &answer);
        if (answer == 'n' || answer == 'N') {
            break;
        }
    }

    return 0;
}