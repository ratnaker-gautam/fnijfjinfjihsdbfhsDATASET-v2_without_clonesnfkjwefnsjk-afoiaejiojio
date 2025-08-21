//LLAMA2-13B DATASET v1.0 Category: Memory Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10
#define CARD_SIZE 2

typedef struct {
    char suit;
    char rank;
} Card;

typedef struct {
    Card cards[ARRAY_SIZE][ARRAY_SIZE];
} GameBoard;

void initGameBoard(GameBoard *board) {
    int i, j;

    for (i = 0; i < ARRAY_SIZE; i++) {
        for (j = 0; j < ARRAY_SIZE; j++) {
            board->cards[i][j].suit = 'H';
            board->cards[i][j].rank = 'A' + (i + j) % 13;
        }
    }
}

void printGameBoard(const GameBoard *board) {
    int i, j;

    printf("Game Board:\n");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("\t");
        for (j = 0; j < ARRAY_SIZE; j++) {
            printf("%c%c", board->cards[i][j].suit, board->cards[i][j].rank);
            printf(" ");
        }
        printf("\n");
    }
}

void shuffleGameBoard(GameBoard *board) {
    int i, j, k;

    for (i = 0; i < ARRAY_SIZE; i++) {
        for (j = 0; j < ARRAY_SIZE; j++) {
            k = rand() % ARRAY_SIZE;
            board->cards[i][j].suit = board->cards[i][k].suit;
            board->cards[i][j].rank = board->cards[i][k].rank;
        }
    }
}

void findMatchingPairs(const GameBoard *board) {
    int i, j;

    for (i = 0; i < ARRAY_SIZE; i++) {
        for (j = 0; j < ARRAY_SIZE; j++) {
            if (board->cards[i][j].suit == board->cards[i][j + 1].suit &&
                    board->cards[i][j].rank == board->cards[i][j + 1].rank) {
                printf("Found matching pair at (%d, %d)!\n", i, j);
            }
        }
    }
}

int main() {
    GameBoard board;

    initGameBoard(&board);
    shuffleGameBoard(&board);

    printGameBoard(&board);

    findMatchingPairs(&board);

    return 0;
}