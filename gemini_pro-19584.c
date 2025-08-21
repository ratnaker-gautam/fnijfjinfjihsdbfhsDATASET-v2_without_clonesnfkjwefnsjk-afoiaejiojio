//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the number of players
#define NUM_PLAYERS 4

// Declare the bingo card data structure
typedef struct bingo_card {
    int numbers[CARD_SIZE][CARD_SIZE];
    int marked[CARD_SIZE][CARD_SIZE];
} bingo_card;

// Declare the player data structure
typedef struct player {
    bingo_card card;
    int score;
} player;

// Declare the game data structure
typedef struct game {
    player players[NUM_PLAYERS];
    int balls[NUM_BALLS];
    int drawn_balls;
} game;

// Function to create a new bingo card
bingo_card create_card() {
    bingo_card card;

    // Generate random numbers for the bingo card
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card.numbers[i][j] = rand() % 75 + 1;
        }
    }

    // Mark all numbers on the bingo card as unmarked
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card.marked[i][j] = 0;
        }
    }

    return card;
}

// Function to create a new game
game create_game() {
    game game;

    // Create a new bingo card for each player
    for (int i = 0; i < NUM_PLAYERS; i++) {
        game.players[i].card = create_card();
    }

    // Generate random numbers for the bingo balls
    for (int i = 0; i < NUM_BALLS; i++) {
        game.balls[i] = rand() % 75 + 1;
    }

    // Set the number of drawn balls to 0
    game.drawn_balls = 0;

    return game;
}

// Function to mark a number on a bingo card
void mark_number(bingo_card *card, int number) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Function to check if a bingo card has won
int check_win(bingo_card *card) {
    // Check for horizontal wins
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            count += card->marked[i][j];
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check for vertical wins
    for (int j = 0; j < CARD_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < CARD_SIZE; i++) {
            count += card->marked[i][j];
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check for diagonal wins
    int count1 = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        count1 += card->marked[i][i];
    }
    if (count1 == CARD_SIZE) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        count2 += card->marked[i][CARD_SIZE - i - 1];
    }
    if (count2 == CARD_SIZE) {
        return 1;
    }

    // No win
    return 0;
}

// Function to play the bingo game
void play_game(game *game) {
    // Draw balls until a player wins
    while (1) {
        // Draw a new ball
        int ball = game->balls[game->drawn_balls++];

        // Mark the ball on each player's card
        for (int i = 0; i < NUM_PLAYERS; i++) {
            mark_number(&game->players[i].card, ball);
        }

        // Check if any player has won
        for (int i = 0; i < NUM_PLAYERS; i++) {
            if (check_win(&game->players[i].card)) {
                // Player has won!
                printf("Player %d has won!\n", i + 1);
                return;
            }
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a new bingo game
    game game = create_game();

    // Play the bingo game
    play_game(&game);

    return 0;
}