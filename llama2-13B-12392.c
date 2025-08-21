//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>

#define MAX_PLAYERS 10
#define MAX_GUESS 10
#define MAX_WORD_LENGTH 20

// Structure to store player information
typedef struct {
    char name[50];
    int score;
} player_t;

// Structure to store word information
typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} word_t;

// Global variable to store the current word
word_t current_word;

// Array to store all players
player_t players[MAX_PLAYERS];

// Function to generate a random word
void generate_word(word_t *word) {
    int i, j;
    char c;

    // Generate a random length for the word
    word->length = rand() % 5 + 1;

    // Generate a random character for the word
    for (i = 0; i < word->length; i++) {
        c = 'a' + (rand() % 26);
        word->word[i] = c;
    }
}

// Function to check if a guess is correct
int check_guess(char *guess, word_t *word) {
    int i;

    // Check if the guess is empty
    if (*guess == '\0') {
        return 0;
    }

    // Check if the guess is the same length as the word
    if (strlen(guess) != word->length) {
        return 0;
    }

    // Check if all characters in the guess match the word
    for (i = 0; i < word->length; i++) {
        if (word->word[i] != guess[i]) {
            return 0;
        }
    }

    return 1;
}

// Function to update the score for a player
void update_score(player_t *player, int score) {
    player->score += score;
}

// Function to display the current word and accept guesses
void display_word_and_guesses(word_t *word) {
    int i;

    // Display the current word
    printf("Current word: %s\n", word->word);

    // Accept guesses from players
    for (i = 0; i < MAX_PLAYERS; i++) {
        char guess[50];
        printf("Player %d's guess: ", i + 1);
        fgets(guess, 50, stdin);
        if (check_guess(guess, word)) {
            update_score(players + i, 1);
        } else {
            update_score(players + i, -1);
        }
    }
}

// Main game loop
int main() {
    int i, j;

    // Initialize the current word and players
    generate_word(&current_word);
    for (i = 0; i < MAX_PLAYERS; i++) {
        players[i].score = 0;
        strcpy(players[i].name, "Player ");
        players[i].name[strcspn(players[i].name, "")] = '\0';
    }

    // Game loop
    while (1) {
        // Display the current word and accept guesses
        display_word_and_guesses(&current_word);

        // Check if all players have guessed correctly
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (players[i].score == 0) {
                break;
            }
        }

        // If all players have guessed correctly, end the game
        if (i == MAX_PLAYERS) {
            break;
        }

        // Generate a new word and repeat the game loop
        generate_word(&current_word);
    }

    // Display the final scores
    for (i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %d's score: %d\n", i + 1, players[i].score);
    }

    return 0;
}