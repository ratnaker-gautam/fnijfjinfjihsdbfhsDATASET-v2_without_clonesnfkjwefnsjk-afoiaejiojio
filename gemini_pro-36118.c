//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define CARD_WIDTH 5
#define CARD_HEIGHT 5

// Number of players
#define NUM_PLAYERS 4

// Maximum number to generate
#define MAX_NUMBER 99

// Bingo card
typedef int BingoCard[CARD_WIDTH][CARD_HEIGHT];

// Player data
typedef struct {
    BingoCard card;
    int score;
} Player;

// Function to generate a random number
int generate_random_number() {
    return rand() % MAX_NUMBER + 1;
}

// Function to generate a bingo card
void generate_bingo_card(BingoCard card) {
    int i, j;

    for (i = 0; i < CARD_WIDTH; i++) {
        for (j = 0; j < CARD_HEIGHT; j++) {
            card[i][j] = generate_random_number();
        }
    }
}

// Function to print a bingo card
void print_bingo_card(BingoCard card) {
    int i, j;

    for (i = 0; i < CARD_WIDTH; i++) {
        for (j = 0; j < CARD_HEIGHT; j++) {
            printf("%2d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a player has won
int check_for_win(BingoCard card) {
    int i, j;
    int winning_combos[5][5] = {
        {1, 1, 1, 1, 1},
        {0, 1, 1, 1, 0},
        {0, 0, 1, 0, 0},
        {0, 1, 1, 1, 0},
        {1, 1, 1, 1, 1}
    };

    for (i = 0; i < CARD_WIDTH; i++) {
        for (j = 0; j < CARD_HEIGHT; j++) {
            if (card[i][j] == 0) {
                winning_combos[i][j] = 0;
            }
        }
    }

    for (i = 0; i < CARD_WIDTH; i++) {
        if (winning_combos[i][0] == 1 && winning_combos[i][1] == 1 && winning_combos[i][2] == 1 && winning_combos[i][3] == 1 && winning_combos[i][4] == 1) {
            return 1;
        }
    }

    for (j = 0; j < CARD_HEIGHT; j++) {
        if (winning_combos[0][j] == 1 && winning_combos[1][j] == 1 && winning_combos[2][j] == 1 && winning_combos[3][j] == 1 && winning_combos[4][j] == 1) {
            return 1;
        }
    }

    if (winning_combos[0][0] == 1 && winning_combos[1][1] == 1 && winning_combos[2][2] == 1 && winning_combos[3][3] == 1 && winning_combos[4][4] == 1) {
        return 1;
    }

    if (winning_combos[0][4] == 1 && winning_combos[1][3] == 1 && winning_combos[2][2] == 1 && winning_combos[3][1] == 1 && winning_combos[4][0] == 1) {
        return 1;
    }

    return 0;
}

// Function to play a game of bingo
void play_bingo() {
    int i, j, k;
    int number;
    BingoCard player_cards[NUM_PLAYERS];
    Player players[NUM_PLAYERS];
    int game_over = 0;

    // Initialize the random number generator
    srand(time(NULL));

    // Generate bingo cards for each player
    for (i = 0; i < NUM_PLAYERS; i++) {
        generate_bingo_card(player_cards[i]);
    }

    // Print the bingo cards
    for (i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's bingo card:\n", i + 1);
        print_bingo_card(player_cards[i]);
        printf("\n");
    }

    // Play the game until someone wins
    while (!game_over) {
        // Generate a random number
        number = generate_random_number();

        // Check if the number is on any of the players' cards
        for (i = 0; i < NUM_PLAYERS; i++) {
            for (j = 0; j < CARD_WIDTH; j++) {
                for (k = 0; k < CARD_HEIGHT; k++) {
                    if (player_cards[i][j][k] == number) {
                        player_cards[i][j][k] = 0;
                        players[i].score++;
                    }
                }
            }
        }

        // Check if any of the players have won
        for (i = 0; i < NUM_PLAYERS; i++) {
            if (check_for_win(player_cards[i])) {
                printf("Player %d wins!\n", i + 1);
                game_over = 1;
                break;
            }
        }
    }
}

int main() {
    // Set the random number generator seed
    srand(time(NULL));

    // Play a game of bingo
    play_bingo();

    return 0;
}