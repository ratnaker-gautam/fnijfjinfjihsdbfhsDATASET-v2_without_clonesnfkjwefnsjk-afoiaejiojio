//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

typedef struct {
    int card[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeCard(BingoCard *card) {
    int numbers[MAX_NUMBER + 1] = {0};
    int col, row;

    for (col = 0; col < BINGO_SIZE; col++) {
        int start = col * 15 + 1;
        int end = start + 14;
        for (row = 0; row < BINGO_SIZE; row++) {
            int num;
            do {
                num = rand() % (end - start + 1) + start;
            } while (numbers[num] || num < start || num > end);
            numbers[num] = 1;
            card->card[row][col] = num;
            card->marked[row][col] = false;
        }
    }
    card->marked[2][2] = true; // Free space in the center
}

void printCard(const BingoCard *card) {
    printf("B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->marked[row][col]) {
                printf(" *  ");
            } else {
                printf("%-2d  ", card->card[row][col]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool checkBingo(const BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card->marked[i][0] && card->marked[i][1] && card->marked[i][2] && card->marked[i][3] && card->marked[i][4]) ||
            (card->marked[0][i] && card->marked[1][i] && card->marked[2][i] && card->marked[3][i] && card->marked[4][i])) {
            return true;
        }
    }
    if ((card->marked[0][0] && card->marked[1][1] && card->marked[2][2] && card->marked[3][3] && card->marked[4][4]) ||
        (card->marked[0][4] && card->marked[1][3] && card->marked[2][2] && card->marked[3][1] && card->marked[4][0])) {
        return true;
    }
    return false;
}

void markNumber(BingoCard *card, int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->card[row][col] == number) {
                card->marked[row][col] = true;
                return;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    
    BingoCard playerCard;
    initializeCard(&playerCard);

    printf("Your Bingo Card:\n");
    printCard(&playerCard);

    while (true) {
        int drawnNumber = rand() % MAX_NUMBER + 1;
        printf("Number Drawn: %d\n", drawnNumber);
        markNumber(&playerCard, drawnNumber);
        printCard(&playerCard);

        if (checkBingo(&playerCard)) {
            printf("Bingo! You have won!\n");
            break;
        }

        char playAgain;
        printf("Do you want to continue drawing numbers? (y/n): ");
        scanf(" %c", &playAgain);
        if (playAgain != 'y') {
            printf("Exiting the game. Thank you for playing!\n");
            break;
        }
    }

    return 0;
}