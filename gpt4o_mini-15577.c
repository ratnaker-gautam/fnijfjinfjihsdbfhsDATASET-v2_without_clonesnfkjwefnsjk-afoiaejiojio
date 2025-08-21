//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUM 75
#define PLAYER_COUNT 2

typedef struct {
    int card[BINGO_SIZE][BINGO_SIZE];
    bool marks[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    int num;
    bool exists;

    srand(time(0));
    for (int col = 0; col < BINGO_SIZE; col++) {
        int lower_bound = col * 15 + 1;
        int upper_bound = lower_bound + 14;
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (row == 2 && col == 2) { // Center free space
                card->card[row][col] = 0; // Represent free space with 0
                card->marks[row][col] = true; // Mark it as "claimed"
                continue;
            }
            do {
                exists = false;
                num = rand() % (upper_bound - lower_bound + 1) + lower_bound;
                for (int check_row = 0; check_row < row; check_row++) {
                    if (card->card[check_row][col] == num) {
                        exists = true;
                        break;
                    }
                }
            } while (exists);
            card->card[row][col] = num;
            card->marks[row][col] = false;
        }
    }
}

void printBingoCard(const BingoCard *card) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->marks[row][col]) {
                printf(" X  ");
            } else {
                printf("%2d  ", card->card[row][col]);
            }
        }
        printf("\n");
    }
}

void markNumber(BingoCard *card, int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->card[row][col] == number) {
                card->marks[row][col] = true;
            }
        }
    }
}

bool checkBingo(const BingoCard *card) {
    // Check rows
    for (int row = 0; row < BINGO_SIZE; row++) {
        bool rowBingo = true;
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (!card->marks[row][col]) {
                rowBingo = false;
                break;
            }
        }
        if (rowBingo) return true;
    }

    // Check columns
    for (int col = 0; col < BINGO_SIZE; col++) {
        bool colBingo = true;
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (!card->marks[row][col]) {
                colBingo = false;
                break;
            }
        }
        if (colBingo) return true;
    }

    // Check diagonals
    bool diagBingo1 = true, diagBingo2 = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!card->marks[i][i]) diagBingo1 = false;
        if (!card->marks[i][BINGO_SIZE - 1 - i]) diagBingo2 = false;
    }
    return diagBingo1 || diagBingo2;
}

void shuffleAndDraw(int *drawnNumbers, int *drawIndex) {
    for (int i = 1; i <= MAX_NUM; i++) {
        drawnNumbers[i - 1] = i;
    }

    srand(time(0));
    for (int i = MAX_NUM - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = drawnNumbers[i];
        drawnNumbers[i] = drawnNumbers[j];
        drawnNumbers[j] = temp;
    }

    *drawIndex = 0;
}

int main() {
    BingoCard cards[PLAYER_COUNT];
    int drawnNumbers[MAX_NUM], drawIndex;

    for (int i = 0; i < PLAYER_COUNT; i++) {
        printf("Initializing Bingo Card for Player %d...\n", i + 1);
        initializeBingoCard(&cards[i]);
        printBingoCard(&cards[i]);
    }

    shuffleAndDraw(drawnNumbers, &drawIndex);

    char choice;
    while (drawIndex < MAX_NUM) {
        printf("Press 'd' to draw the next number or 'q' to quit: ");
        scanf(" %c", &choice);
        if (choice == 'q') break;

        int number = drawnNumbers[drawIndex++];
        printf("Drawn Number: %d\n", number);

        for (int i = 0; i < PLAYER_COUNT; i++) {
            markNumber(&cards[i], number);
            printBingoCard(&cards[i]);
            if (checkBingo(&cards[i])) {
                printf("Player %d wins!\n", i + 1);
                return 0;
            }
        }
    }

    printf("Game over!\n");
    return 0;
}