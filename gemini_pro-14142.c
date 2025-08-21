//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of players
#define NUM_PLAYERS 4

// Define the maximum number of balls to draw
#define MAX_BALLS 75

// Create a struct to represent a bingo card
typedef struct {
    int numbers[CARD_SIZE][CARD_SIZE];
    int marked[CARD_SIZE][CARD_SIZE];
} BingoCard;

// Create a struct to represent a player
typedef struct {
    BingoCard card;
    int score;
} Player;

// Create a function to initialize a bingo card
void init_card(BingoCard *card) {
    int i, j;
    
    // Fill the numbers array with random numbers
    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < CARD_SIZE; j++) {
            card->numbers[i][j] = rand() % MAX_BALLS + 1;
        }
    }
    
    // Initialize the marked array to all zeros
    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < CARD_SIZE; j++) {
            card->marked[i][j] = 0;
        }
    }
}

// Create a function to print a bingo card
void print_card(BingoCard *card) {
    int i, j;

    // Print the numbers array
    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < CARD_SIZE; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
    
    // Print the marked array
    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < CARD_SIZE; j++) {
            printf("%2d ", card->marked[i][j]);
        }
        printf("\n");
    }
}

// Create a function to mark a number on a bingo card
void mark_number(BingoCard *card, int number) {
    int i, j;

    // Find the number in the numbers array
    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < CARD_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                // Mark the number in the marked array
                card->marked[i][j] = 1;
            }
        }
    }
}

// Create a function to check if a bingo card has won
int check_for_win(BingoCard *card) {
    int i, j;
    int win = 0;

    // Check for a horizontal win
    for (i = 0; i < CARD_SIZE; i++) {
        win = 1;
        for (j = 0; j < CARD_SIZE; j++) {
            if (card->marked[i][j] == 0) {
                win = 0;
            }
        }
        if (win) {
            return 1;
        }
    }

    // Check for a vertical win
    for (j = 0; j < CARD_SIZE; j++) {
        win = 1;
        for (i = 0; i < CARD_SIZE; i++) {
            if (card->marked[i][j] == 0) {
                win = 0;
            }
        }
        if (win) {
            return 1;
        }
    }

    // Check for a diagonal win
    win = 1;
    for (i = 0; i < CARD_SIZE; i++) {
        if (card->marked[i][i] == 0) {
            win = 0;
        }
    }
    if (win) {
        return 1;
    }

    win = 1;
    for (i = 0; i < CARD_SIZE; i++) {
        if (card->marked[i][CARD_SIZE - 1 - i] == 0) {
            win = 0;
        }
    }
    if (win) {
        return 1;
    }

    // No win
    return 0;
}

// Create a function to draw a ball
int draw_ball() {
    return rand() % MAX_BALLS + 1;
}

// Main function
int main() {
    int i, j, k;
    int ball;
    int winner = 0;
    int winning_player;

    // Initialize the random number generator
    srand(time(NULL));

    // Create the players
    Player players[NUM_PLAYERS];

    // Initialize the players' cards
    for (i = 0; i < NUM_PLAYERS; i++) {
        init_card(&players[i].card);
    }

    // Print the players' cards
    for (i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's card:\n", i + 1);
        print_card(&players[i].card);
        printf("\n");
    }

    // Draw balls until a winner is found
    while (!winner) {
        // Draw a ball
        ball = draw_ball();

        // Mark the number on each player's card
        for (i = 0; i < NUM_PLAYERS; i++) {
            mark_number(&players[i].card, ball);
        }

        // Print the ball
        printf("Ball drawn: %d\n", ball);

        // Check if any player has won
        for (i = 0; i < NUM_PLAYERS; i++) {
            if (check_for_win(&players[i].card)) {
                winner = 1;
                winning_player = i;
            }
        }
    }

    // Print the winning player's card
    printf("Player %d's winning card:\n", winning_player + 1);
    print_card(&players[winning_player].card);

    return 0;
}