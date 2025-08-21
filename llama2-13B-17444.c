//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Define game variables
char game_state = 'P'; // 'P' for "playing" or 'E' for "ending"
int score = 0;
int turn = 0;
char guess[WIDTH]; // Guess letter
char word[WIDTH]; // Word to guess

// Define game functions
void start_game();
void print_word();
void print_guess();
void check_guess();
void handle_input();

int main() {
    start_game();
    return 0;
}

void start_game() {
    printf("Welcome to Hangman!\n");
    srand(time(NULL)); // Seed random number generator
    word[0] = 'a'; // Start with a random word
    word[1] = word[2] = word[3] = ' '; // Pad word with spaces
    for (int i = 4; i < WIDTH; i++) {
        word[i] = 'a' + (rand() % 26); // Random letter
    }
    game_state = 'P'; // Start in "playing" state
    turn = 0; // Start with 0 turns
    printf("Guess a letter: ");
    fgets(guess, 1, stdin); // Read user input
    handle_input();
}

void print_word() {
    printf("_ _ _ _ _ _ _ _ _ _ _\n");
    for (int i = 0; i < WIDTH; i++) {
        if (word[i] != ' ') {
            printf("%c", word[i]);
        } else {
            printf("_");
        }
    }
    printf("\n");
}

void print_guess() {
    printf("Your guess: %s\n", guess);
}

void check_guess() {
    int found = 0;
    for (int i = 0; i < WIDTH; i++) {
        if (guess[i] == word[i]) {
            found++;
        }
    }
    if (found == WIDTH) {
        game_state = 'E'; // Game over, winner!
    } else {
        game_state = 'P'; // Game over, lose
    }
}

void handle_input() {
    if (game_state == 'P') {
        // Check if user input is a letter
        if (isalpha(guess[0])) {
            // Add letter to word
            for (int i = 0; i < WIDTH; i++) {
                if (word[i] == ' ') {
                    word[i] = guess[0];
                    break;
                }
            }
            // Check if word is complete
            check_guess();
        } else {
            printf("Invalid input. Please enter a letter.\n");
        }
    } else if (game_state == 'E') {
        // Print final word and end program
        print_word();
        printf("You lost. The word was: %s\n", word);
        exit(0);
    }
}