//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define CARD_WIDTH 5
#define CARD_HEIGHT 5

// Number of players
#define NUM_PLAYERS 4

// Maximum number of balls to draw
#define MAX_BALLS 75

// Bingo card data structure
typedef struct {
    int numbers[CARD_WIDTH * CARD_HEIGHT];
    int marked[CARD_WIDTH * CARD_HEIGHT];
} BingoCard;

// Player data structure
typedef struct {
    BingoCard card;
    int score;
} Player;

// Function to create a new bingo card
BingoCard create_card() {
    BingoCard card;

    // Initialize the card with random numbers
    for (int i = 0; i < CARD_WIDTH * CARD_HEIGHT; i++) {
        card.numbers[i] = rand() % MAX_BALLS + 1;
    }

    // Initialize the marked array to all zeros
    for (int i = 0; i < CARD_WIDTH * CARD_HEIGHT; i++) {
        card.marked[i] = 0;
    }

    return card;
}

// Function to print a bingo card
void print_card(BingoCard card) {
    for (int i = 0; i < CARD_WIDTH * CARD_HEIGHT; i++) {
        printf("%2d ", card.numbers[i]);
        if ((i + 1) % CARD_WIDTH == 0) {
            printf("\n");
        }
    }
}

// Function to mark a number on a bingo card
void mark_number(BingoCard *card, int number) {
    for (int i = 0; i < CARD_WIDTH * CARD_HEIGHT; i++) {
        if (card->numbers[i] == number) {
            card->marked[i] = 1;
            return;
        }
    }
}

// Function to check if a bingo card has won
int check_win(BingoCard card) {
    // Check rows
    for (int i = 0; i < CARD_WIDTH; i++) {
        int row_count = 0;
        for (int j = 0; j < CARD_HEIGHT; j++) {
            row_count += card.marked[i * CARD_WIDTH + j];
        }
        if (row_count == CARD_WIDTH) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < CARD_HEIGHT; i++) {
        int col_count = 0;
        for (int j = 0; j < CARD_WIDTH; j++) {
            col_count += card.marked[j * CARD_WIDTH + i];
        }
        if (col_count == CARD_HEIGHT) {
            return 1;
        }
    }

    // Check diagonals
    int diag1_count = 0;
    int diag2_count = 0;
    for (int i = 0; i < CARD_WIDTH; i++) {
        diag1_count += card.marked[i * CARD_WIDTH + i];
        diag2_count += card.marked[(CARD_WIDTH - 1 - i) * CARD_WIDTH + i];
    }
    if (diag1_count == CARD_WIDTH || diag2_count == CARD_WIDTH) {
        return 1;
    }

    return 0;
}

// Function to play a round of bingo
void play_round(Player *players, int num_players, int *balls_drawn) {
    // Draw a random ball
    int ball = rand() % MAX_BALLS + 1;
    balls_drawn[ball - 1] = 1;

    // Mark the ball on each player's card
    for (int i = 0; i < num_players; i++) {
        mark_number(&players[i].card, ball);
    }

    // Check if any player has won
    for (int i = 0; i < num_players; i++) {
        if (check_win(players[i].card)) {
            players[i].score++;
            printf("Player %d wins!\n", i + 1);
        }
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the players
    Player players[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].card = create_card();
        players[i].score = 0;
    }

    // Draw balls until someone wins
    int balls_drawn[MAX_BALLS];
    for (int i = 0; i < MAX_BALLS; i++) {
        balls_drawn[i] = 0;
    }
    while (1) {
        play_round(players, NUM_PLAYERS, balls_drawn);

        // Check if all balls have been drawn
        int all_drawn = 1;
        for (int i = 0; i < MAX_BALLS; i++) {
            if (!balls_drawn[i]) {
                all_drawn = 0;
                break;
            }
        }
        if (all_drawn) {
            break;
        }
    }

    // Print the final scores
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: %d wins\n", i + 1, players[i].score);
    }

    return 0;
}