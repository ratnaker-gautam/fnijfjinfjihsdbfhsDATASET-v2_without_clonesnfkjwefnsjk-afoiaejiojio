//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_GUESSES 10

// Structure to store player information
typedef struct {
    char name[50];
    int score;
} player_t;

// Global variables to store game state
static player_t players[MAX_PLAYERS];
static int game_state = 0; // 0 = not started, 1 = in progress, 2 = finished
static int round_num = 0; // current round number

// Function to generate a random word for the game
static char *generate_word(void) {
    // Generate a random word from the dictionary
    char *word = malloc(50 * sizeof(char));
    srand(time(NULL));
    for (int i = 0; i < 50; i++) {
        word[i] = 'a' + (rand() % 26);
    }
    return word;
}

// Function to check if a guess is correct
static int is_correct(char *guess, char *word) {
    int i = 0;
    while (guess[i] != '\0') {
        if (guess[i] != word[i]) {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to update player scores and print the current state of the game
static void update_scores(void) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].score += (round_num % 2) * 2;
        printf("Player %d: %d\n", i + 1, players[i].score);
    }
}

// Function to start a new round
static void start_round(void) {
    game_state = 1;
    round_num++;
    char *word = generate_word();
    printf("Word: %s\n", word);
}

// Function to handle player guesses
static void handle_guess(char *guess) {
    int i = 0;
    char correct = 0;
    while (guess[i] != '\0') {
        if (is_correct(guess, players[i].name)) {
            correct = 1;
            break;
        }
        i++;
    }
    if (correct) {
        players[i].score++;
        update_scores();
    } else {
        printf("Incorrect guess. Try again.\n");
    }
}

int main(void) {
    // Initialize players and game state
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].score = 0;
    }
    game_state = 0;

    // Main game loop
    while (game_state == 1) {
        start_round();
        for (int i = 0; i < MAX_PLAYERS; i++) {
            printf("Player %d: ", i + 1);
            fgets(players[i].name, 50, stdin);
            handle_guess(players[i].name);
        }
    }

    // Print final scores
    update_scores();
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %d: %d\n", i + 1, players[i].score);
    }

    return 0;
}