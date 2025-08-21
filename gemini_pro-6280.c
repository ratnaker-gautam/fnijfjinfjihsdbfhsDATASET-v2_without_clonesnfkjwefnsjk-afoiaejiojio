//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_CARDS 16
#define PAIRS_REQUIRED 8

// Card struct
typedef struct Card {
    int value;
    bool is_revealed;
} Card;

// Game struct
typedef struct Game {
    Card cards[MAX_CARDS];
    int num_pairs_found;
} Game;

// Function to create a new game
Game *create_game() {
    Game *game = malloc(sizeof(Game));
    if (!game) {
        return NULL;
    }

    // Initialize game data
    game->num_pairs_found = 0;
    for (int i = 0; i < MAX_CARDS; i++) {
        game->cards[i].is_revealed = false;
        game->cards[i].value = i % (MAX_CARDS / 2);
    }

    // Randomize card order
    srand(time(NULL));
    for (int i = 0; i < MAX_CARDS; i++) {
        int j = rand() % MAX_CARDS;
        Card temp = game->cards[i];
        game->cards[i] = game->cards[j];
        game->cards[j] = temp;
    }

    return game;
}

// Function to destroy a game
void destroy_game(Game *game) {
    free(game);
}

// Function to play the game
void play_game(Game *game) {
    // Game loop
    while (game->num_pairs_found < PAIRS_REQUIRED) {
        // Get player input
        int card1, card2;
        printf("Enter two card indices (0-15): ");
        scanf("%d %d", &card1, &card2);

        // Check if input is valid
        if (card1 < 0 || card1 >= MAX_CARDS || card2 < 0 || card2 >= MAX_CARDS) {
            printf("Invalid input. Please enter indices between 0 and 15.\n");
            continue;
        }

        // Check if cards are already revealed
        if (game->cards[card1].is_revealed || game->cards[card2].is_revealed) {
            printf("One or both cards are already revealed. Please choose again.\n");
            continue;
        }

        // Reveal cards
        game->cards[card1].is_revealed = true;
        game->cards[card2].is_revealed = true;

        // Check if cards match
        if (game->cards[card1].value == game->cards[card2].value) {
            // Cards match! Increment pairs found counter
            game->num_pairs_found++;
            printf("Cards match!\n");
        } else {
            // Cards don't match. Hide them again
            game->cards[card1].is_revealed = false;
            game->cards[card2].is_revealed = false;
            printf("Cards don't match. Please try again.\n");
        }

        // Print game board
        print_game_board(game);
    }

    // Game over
    printf("Congratulations! You found all the pairs!\n");
}

// Function to print the game board
void print_game_board(Game *game) {
    printf("    ");
    for (int i = 0; i < MAX_CARDS; i++) {
        printf("%2d ", i);
    }
    printf("\n");

    for (int i = 0; i < MAX_CARDS; i++) {
        printf("%2d ", i);
        for (int j = 0; j < MAX_CARDS; j++) {
            if (game->cards[j].is_revealed) {
                printf("%2d ", game->cards[j].value);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Create a new game
    Game *game = create_game();

    // Play the game
    play_game(game);

    // Destroy the game
    destroy_game(game);

    return 0;
}