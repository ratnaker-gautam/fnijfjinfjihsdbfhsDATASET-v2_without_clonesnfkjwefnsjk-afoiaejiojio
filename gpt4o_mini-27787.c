//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5

typedef struct {
    int number;
    bool marked;
} Cell;

typedef struct {
    Cell grid[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeCard(BingoCard *card) {
    int num;
    bool unique;

    srand(time(NULL));
    
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            do {
                unique = true;
                num = (rand() % 75) + 1; // Numbers from 1 to 75
                for (int x = 0; x < i; x++) {
                    for (int y = 0; y < BINGO_SIZE; y++) {
                        if (card->grid[x][y].number == num) {
                            unique = false;
                        }
                    }
                }
                for (int y = 0; y < j; y++) {
                    if (card->grid[i][y].number == num) {
                        unique = false;
                    }
                }
            } while (!unique);
            card->grid[i][j].number = num;
            card->grid[i][j].marked = false;
        }
    }

    card->grid[2][2].number = 0; // Free space for classic Bingo
    card->grid[2][2].marked = true; // Mark the free space
}

void printCard(const BingoCard *card) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->grid[i][j].marked) {
                printf("[%2d] ", card->grid[i][j].number);
            } else {
                printf(" %2d  ", card->grid[i][j].number);
            }
        }
        printf("\n");
    }
}

bool checkBingo(const BingoCard *card) {
    // Check rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool row_bingo = true;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (!card->grid[i][j].marked) {
                row_bingo = false;
                break;
            }
        }
        if (row_bingo) return true;
    }

    // Check columns
    for (int j = 0; j < BINGO_SIZE; j++) {
        bool col_bingo = true;
        for (int i = 0; i < BINGO_SIZE; i++) {
            if (!card->grid[i][j].marked) {
                col_bingo = false;
                break;
            }
        }
        if (col_bingo) return true;
    }

    // Check diagonals
    bool diag1_bingo = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!card->grid[i][i].marked) {
            diag1_bingo = false;
            break;
        }
    }
    if (diag1_bingo) return true;

    bool diag2_bingo = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!card->grid[i][BINGO_SIZE - 1 - i].marked) {
            diag2_bingo = false;
            break;
        }
    }
    return diag2_bingo;
}

void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->grid[i][j].number == number) {
                card->grid[i][j].marked = true;
            }
        }
    }
}

int main() {
    BingoCard card;
    int number, called_number;
    bool isBingo = false;

    initializeCard(&card);
    printf("Your Bingo Card:\n");
    printCard(&card);

    while (!isBingo) {
        printf("\nEnter a number called (1-75): ");
        scanf("%d", &called_number);

        if (called_number < 1 || called_number > 75) {
            printf("Invalid number! Please enter a number between 1 and 75.\n");
            continue;
        }

        markNumber(&card, called_number);

        printf("Updated Bingo Card:\n");
        printCard(&card);

        isBingo = checkBingo(&card);
        if (isBingo) {
            printf("Bingo! You've won!\n");
        }
    }

    return 0;
}