//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Alan Turing
// Bingo Simulator

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Structure to represent a bingo card
typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

// Function to initialize a bingo card
void init_card(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card->numbers[i][j] = rand() % MAX_NUMBER + 1;
        }
    }
}

// Function to print a bingo card
void print_card(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a card has bingo
int check_bingo(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        int row_bingo = 1;
        int col_bingo = 1;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->numbers[i][j] != 0) {
                row_bingo = 0;
                break;
            }
            if (card->numbers[j][i] != 0) {
                col_bingo = 0;
                break;
            }
        }
        if (row_bingo || col_bingo) {
            return 1;
        }
    }
    return 0;
}

// Function to simulate a bingo game
void bingo_game() {
    // Initialize the bingo card
    BingoCard card;
    init_card(&card);

    // Print the bingo card
    printf("Bingo Card:\n");
    print_card(&card);

    // Check if the card has bingo
    if (check_bingo(&card)) {
        printf("You have bingo!\n");
    } else {
        printf("Sorry, no bingo.\n");
    }
}

// Main function
int main() {
    // Simulate a bingo game
    bingo_game();

    return 0;
}