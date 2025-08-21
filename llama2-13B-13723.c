//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 2
#define MAX_GUESSES 10
#define MAX_WORD_LENGTH 20

// Structure to hold player data
typedef struct {
    char name[50];
    int guesses;
    int correct;
} player_t;

// Function to initialize player data
void init_players(player_t *players, int num_players) {
    int i;

    for (i = 0; i < num_players; i++) {
        players[i].guesses = 0;
        players[i].correct = 0;
        strcpy(players[i].name, "Player ");
        players[i].name[strcspn(players[i].name, " \n")] = 0;
    }
}

// Function to handle player input
void handle_input(player_t *players, int num_players, char *input) {
    int i;

    for (i = 0; i < num_players; i++) {
        if (strcmp(input, players[i].name) == 0) {
            players[i].guesses++;
            if (players[i].guesses == MAX_GUESSES) {
                printf("Player %s has reached the maximum number of guesses.\n", players[i].name);
            }
            break;
        }
    }
}

// Function to generate a word and display it to the players
void generate_word(player_t *players, int num_players) {
    int len = rand() % MAX_WORD_LENGTH + 1;
    char word[len];
    int i;

    for (i = 0; i < len; i++) {
        word[i] = 'a' + rand() % 26;
    }

    printf("The word is: %s\n", word);
}

// Function to check if a player has guessed the word correctly
void check_correctness(player_t *players, int num_players, char *word) {
    int i;

    for (i = 0; i < num_players; i++) {
        if (strcmp(word, players[i].name) == 0) {
            players[i].correct++;
            printf("Player %s has guessed the word correctly!\n", players[i].name);
        }
    }
}

int main() {
    srand(time(NULL));

    // Initialize player data
    player_t players[MAX_PLAYERS];
    init_players(players, MAX_PLAYERS);

    // Generate a word and display it to the players
    generate_word(players, MAX_PLAYERS);

    // Loop until both players have reached the maximum number of guesses
    while (1) {
        // Display the word to the players and get their input
        printf("Guess a letter: ");
        char input[50];
        fgets(input, 50, stdin);

        // Handle player input
        handle_input(players, MAX_PLAYERS, input);

        // Check if a player has guessed the word correctly
        check_correctness(players, MAX_PLAYERS, players[0].name);

        // Display the correctness of each player
        printf("Correctness: ");
        for (int i = 0; i < MAX_PLAYERS; i++) {
            printf("%d%,", players[i].correct);
        }
        printf("\n");

        // Exit the game if both players have reached the maximum number of guesses
        if (players[0].guesses == MAX_GUESSES && players[1].guesses == MAX_GUESSES) {
            break;
        }
    }

    return 0;
}