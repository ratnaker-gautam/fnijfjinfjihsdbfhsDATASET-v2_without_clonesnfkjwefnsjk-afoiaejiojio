//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_WIN_COUNT 5

typedef struct {
    int number;
    int marked;
} BingoCell;

typedef struct {
    BingoCell cells[BINGO_SIZE][BINGO_SIZE];
    int marked_rows;
    int marked_cols;
    int marked_diagonals;
} BingoCard;

void print_card(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", card->cells[i][j].number);
        }
        printf("\n");
    }
    printf("\n");
}

int check_win(BingoCard *card) {
    // Check rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        int marked_count = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            marked_count += card->cells[i][j].marked;
        }
        if (marked_count == BINGO_WIN_COUNT) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BINGO_SIZE; j++) {
        int marked_count = 0;
        for (int i = 0; i < BINGO_SIZE; i++) {
            marked_count += card->cells[i][j].marked;
        }
        if (marked_count == BINGO_WIN_COUNT) {
            return 1;
        }
    }

    // Check diagonals
    int marked_count_diag1 = 0;
    int marked_count_diag2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        marked_count_diag1 += card->cells[i][i].marked;
        marked_count_diag2 += card->cells[i][BINGO_SIZE - 1 - i].marked;
    }
    if (marked_count_diag1 == BINGO_WIN_COUNT || marked_count_diag2 == BINGO_WIN_COUNT) {
        return 1;
    }

    return 0;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a bingo card
    BingoCard card;
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card.cells[i][j].number = rand() % 90 + 1;
            card.cells[i][j].marked = 0;
        }
    }

    // Print the bingo card
    print_card(&card);

    // Play the game
    int number;
    while (1) {
        // Get a random number
        number = rand() % 90 + 1;

        // Mark the number on the card
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (card.cells[i][j].number == number) {
                    card.cells[i][j].marked = 1;
                }
            }
        }

        // Print the bingo card
        print_card(&card);

        // Check if the player has won
        if (check_win(&card)) {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}