//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define NUM_BALLS 75
#define NUM_PLAYERS 4
#define NUM_DRAWS 1000

// Data structures
typedef struct {
    int drawn[NUM_BALLS];
} BingoBoard;

typedef struct {
    BingoBoard board;
    int score;
} BingoPlayer;

// Function prototypes
void init_board(BingoBoard *board);
void draw_ball(int *ball);
void mark_board(BingoBoard *board, int ball);
void check_for_bingo(BingoPlayer *player);
void print_board(BingoBoard *board);
void print_winner(BingoPlayer *player);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the players
    BingoPlayer players[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        init_board(&players[i].board);
        players[i].score = 0;
    }

    // Draw the balls
    int balls[NUM_BALLS];
    for (int i = 0; i < NUM_BALLS; i++) {
        draw_ball(&balls[i]);
    }

    // Play the game
    for (int i = 0; i < NUM_DRAWS; i++) {
        // Draw a ball
        int ball;
        draw_ball(&ball);

        // Mark the players' boards
        for (int j = 0; j < NUM_PLAYERS; j++) {
            mark_board(&players[j].board, ball);
        }

        // Check for bingo
        for (int j = 0; j < NUM_PLAYERS; j++) {
            check_for_bingo(&players[j]);
        }
    }

    // Print the winner
    print_winner(players);

    return 0;
}

// Initialize the board
void init_board(BingoBoard *board) {
    for (int i = 0; i < NUM_BALLS; i++) {
        board->drawn[i] = 0;
    }
}

// Draw a ball
void draw_ball(int *ball) {
    *ball = rand() % NUM_BALLS + 1;
}

// Mark the board
void mark_board(BingoBoard *board, int ball) {
    board->drawn[ball - 1] = 1;
}

// Check for bingo
void check_for_bingo(BingoPlayer *player) {
    int score = 0;

    // Check the rows
    for (int i = 0; i < 5; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            if (player->board.drawn[i * 5 + j]) {
                count++;
            }
        }
        score += (count == 5);
    }

    // Check the columns
    for (int i = 0; i < 5; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            if (player->board.drawn[j * 5 + i]) {
                count++;
            }
        }
        score += (count == 5);
    }

    // Check the diagonals
    int count1 = 0;
    for (int i = 0; i < 5; i++) {
        if (player->board.drawn[i * 5 + i]) {
            count1++;
        }
    }
    score += (count1 == 5);

    int count2 = 0;
    for (int i = 0; i < 5; i++) {
        if (player->board.drawn[i * 5 + 4 - i]) {
            count2++;
        }
    }
    score += (count2 == 5);

    player->score = score;
}

// Print the board
void print_board(BingoBoard *board) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", board->drawn[i * 5 + j]);
        }
        printf("\n");
    }
}

// Print the winner
void print_winner(BingoPlayer *players) {
    int max_score = 0;
    int winner_index = -1;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (players[i].score > max_score) {
            max_score = players[i].score;
            winner_index = i;
        }
    }

    if (winner_index == -1) {
        printf("No winner.\n");
    } else {
        printf("Player %d wins with a score of %d.\n", winner_index + 1, max_score);
    }
}