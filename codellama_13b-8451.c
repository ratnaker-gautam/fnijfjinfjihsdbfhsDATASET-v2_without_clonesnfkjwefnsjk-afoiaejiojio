//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: single-threaded
// Bingo Simulator
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BINGO_BOARD_SIZE 5
#define BINGO_CARD_SIZE 5
#define BINGO_NUM_CARDS 10

// Structure to represent a bingo card
typedef struct {
    int numbers[BINGO_BOARD_SIZE][BINGO_BOARD_SIZE];
    int marked[BINGO_BOARD_SIZE][BINGO_BOARD_SIZE];
} bingo_card;

// Function to generate a random number
int rand_num() {
    return rand() % 100;
}

// Function to print a bingo board
void print_board(bingo_card *board) {
    for (int i = 0; i < BINGO_BOARD_SIZE; i++) {
        for (int j = 0; j < BINGO_BOARD_SIZE; j++) {
            printf("%3d", board->numbers[i][j]);
        }
        printf("\n");
    }
}

// Function to print a bingo card
void print_card(bingo_card *card) {
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        for (int j = 0; j < BINGO_CARD_SIZE; j++) {
            printf("%3d", card->numbers[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a card has a bingo
int check_bingo(bingo_card *card) {
    for (int i = 0; i < BINGO_BOARD_SIZE; i++) {
        int row_bingo = 1;
        int col_bingo = 1;
        for (int j = 0; j < BINGO_BOARD_SIZE; j++) {
            if (card->marked[i][j] == 0) {
                row_bingo = 0;
            }
            if (card->marked[j][i] == 0) {
                col_bingo = 0;
            }
        }
        if (row_bingo || col_bingo) {
            return 1;
        }
    }
    return 0;
}

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Initialize bingo board
    bingo_card board;
    for (int i = 0; i < BINGO_BOARD_SIZE; i++) {
        for (int j = 0; j < BINGO_BOARD_SIZE; j++) {
            board.numbers[i][j] = rand_num();
            board.marked[i][j] = 0;
        }
    }

    // Initialize bingo cards
    bingo_card cards[BINGO_NUM_CARDS];
    for (int i = 0; i < BINGO_NUM_CARDS; i++) {
        for (int j = 0; j < BINGO_CARD_SIZE; j++) {
            cards[i].numbers[j][j] = rand_num();
            cards[i].marked[j][j] = 0;
        }
    }

    // Print bingo board and cards
    printf("Bingo Board:\n");
    print_board(&board);
    printf("\n");
    printf("Bingo Cards:\n");
    for (int i = 0; i < BINGO_NUM_CARDS; i++) {
        print_card(&cards[i]);
        printf("\n");
    }

    // Draw numbers and check for bingo
    while (1) {
        int num = rand_num();
        printf("Drawing number %d\n", num);
        for (int i = 0; i < BINGO_BOARD_SIZE; i++) {
            for (int j = 0; j < BINGO_BOARD_SIZE; j++) {
                if (board.numbers[i][j] == num) {
                    board.marked[i][j] = 1;
                }
            }
        }
        for (int i = 0; i < BINGO_NUM_CARDS; i++) {
            for (int j = 0; j < BINGO_CARD_SIZE; j++) {
                if (cards[i].numbers[j][j] == num) {
                    cards[i].marked[j][j] = 1;
                }
            }
        }
        for (int i = 0; i < BINGO_NUM_CARDS; i++) {
            if (check_bingo(&cards[i])) {
                printf("Player %d has bingo!\n", i + 1);
                return 0;
            }
        }
    }

    return 0;
}