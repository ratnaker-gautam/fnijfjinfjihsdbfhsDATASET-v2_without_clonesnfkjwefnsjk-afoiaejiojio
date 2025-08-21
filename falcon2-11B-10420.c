//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to hold the state of the game
struct MemoryGame {
    int cards[16];
    int rows;
    int columns;
};

// Function to initialize the game state
void initGame(struct MemoryGame* game) {
    srand(time(NULL));
    for (int i = 0; i < 16; i++) {
        game->cards[i] = rand() % 16;
    }
    game->rows = 4;
    game->columns = 4;
}

// Function to print the game state
void printGame(struct MemoryGame* game) {
    for (int i = 0; i < game->rows; i++) {
        for (int j = 0; j < game->columns; j++) {
            printf("%d ", game->cards[i * game->columns + j]);
        }
        printf("\n");
    }
}

// Function to flip a card
void flipCard(struct MemoryGame* game, int row, int column) {
    if (game->cards[row * game->columns + column] % 2 == 0) {
        game->cards[row * game->columns + column] = 15 - game->cards[row * game->columns + column];
    }
}

// Function to check if the game is won
int isGameWon(struct MemoryGame* game) {
    for (int i = 0; i < game->rows; i++) {
        for (int j = 0; j < game->columns; j++) {
            if (game->cards[i * game->columns + j] % 2!= 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to play the game
void playGame(struct MemoryGame* game) {
    int turn = 0;
    int rowsTurn = 0;
    int columnsTurn = 0;
    while (turn < 8) {
        printGame(game);
        printf("Turn %d\n", turn + 1);
        printf("Flip a card? (y/n): ");
        char choice;
        scanf(" %c", &choice);
        if (choice == 'y') {
            int row, column;
            printf("Enter row and column (separated by a space): ");
            scanf(" %d %d", &row, &column);
            flipCard(game, row, column);
            if (isGameWon(game)) {
                printf("You win!\n");
                break;
            }
            if (rowsTurn == game->columns) {
                rowsTurn = 0;
                columnsTurn = columnsTurn + 1;
            } else {
                rowsTurn = rowsTurn + 1;
            }
            turn = turn + 1;
        } else {
            printf("Invalid input. Try again.\n");
        }
    }
}

int main() {
    struct MemoryGame game;
    initGame(&game);
    playGame(&game);
    return 0;
}