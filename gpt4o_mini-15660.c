//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_GUESSES 5
#define MAX_LENGTH 100

void print_welcome() {
    printf("*****************************************\n");
    printf("**      Welcome to the Silly Guessing   **\n");
    printf("**             Game of Awkward           **\n");
    printf("*****************************************\n");
    printf("You have 5 guesses to discover my secret word!\n");
    printf("Guess it right, and you'll earn my eternal admiration!\n");
    printf("If you fail, well... you’ll just have to live with that.\n");
}

void print_game_over(const char* secret_word, int won) {
    if (won) {
        printf("🎉 Congratulations! You guessed the word: %s! 🎉\n", secret_word);
    } else {
        printf("😱 Oh no! You ran out of guesses! The secret word was: %s.\n", secret_word);
    }
}

const char* generate_secret_word() {
    const char* words[] = {
        "banana", "unicorn", "beetroot", "galactic", "dinosaur",
        "sneeze", "flibbertigibbet", "gobbledygook", "quirky", "zombie"
    };
    return words[rand() % 10];
}

int main() {
    srand(time(NULL));
    
    char guess[MAX_LENGTH];
    const char* secret_word = generate_secret_word();
    int guesses_taken = 0;
    int won = 0;

    print_welcome();

    while (guesses_taken < MAX_GUESSES) {
        printf("Guess #%d: ", guesses_taken + 1);
        fgets(guess, sizeof(guess), stdin);
        guess[strcspn(guess, "\n")] = 0; // Remove trailing newline
        
        // Lowercase conversion for comparison (optional, just to make it fun)
        for(int i = 0; guess[i]; i++){
            guess[i] = tolower(guess[i]);
        }

        // Alphabetical comparison (this could lead to some misunderstandings)
        if (strcmp(guess, secret_word) == 0) {
            won = 1;
            break;
        }

        // If the guess is not the secret word, give a funny hint.
        printf("Hmm... that's not it! Here's a silly hint: ");
        
        if (strncmp(guess, secret_word, 1) == 0) {
            printf("Your guess starts with the same letter! 🤔\n");
        } else {
            printf("Not even close! Try something more whimsical! 🎭\n");
        }

        guesses_taken++;
    }

    print_game_over(secret_word, won);
    
    printf("Thanks for playing! Remember, in the game of life, a guess a day keeps boredom away! 😄\n");
    
    return 0;
}