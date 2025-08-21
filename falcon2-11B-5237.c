//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int row;
    int column;
    int value;
} Card;

typedef struct {
    int count;
    Card cards[5];
} BingoGame;

void initializeBingoGame(BingoGame *game) {
    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        game->cards[i].row = rand() % 5;
        game->cards[i].column = rand() % 5;
        game->cards[i].value = rand() % 25 + 1;
    }

    game->count = 0;
}

void printBingoGame(BingoGame *game) {
    printf("Game:\n");
    for (int i = 0; i < 5; i++) {
        printf("Card %d:\n", i + 1);
        printf("Row: %d, Column: %d, Value: %d\n",
               game->cards[i].row, game->cards[i].column, game->cards[i].value);
    }
}

int main() {
    BingoGame game;
    initializeBingoGame(&game);

    printf("Game:\n");
    printBingoGame(&game);

    for (int i = 0; i < 5; i++) {
        printf("Calling out number %d...\n", i + 1);
        if (game.count == 0) {
            printf("Bingo!\n");
            return 0;
        }
    }

    printf("No bingo this round.\n");

    return 0;
}