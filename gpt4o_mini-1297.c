//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card->marked[i][j] = false;
        }
    }
    
    int count = 0;
    int num;
    while (count < BINGO_SIZE * BINGO_SIZE) {
        num = rand() % MAX_NUMBER + 1;
        bool unique = true;
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (card->numbers[i][j] == num) {
                    unique = false;
                    break;
                }
            }
            if (!unique) break;
        }
        if (unique) {
            card->numbers[count / BINGO_SIZE][count % BINGO_SIZE] = num;
            count++;
        }
    }
    card->numbers[2][2] = 0; // Free space
}

void displayBingoCard(BingoCard card) {
    printf("\nAlas! Behold the Bingo card of fate:\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card.marked[i][j]) {
                printf("[X] ");
            } else {
                printf("[%2d] ", card.numbers[i][j]);
            }
        }
        printf("\n");
    }
}

bool checkWin(BingoCard card) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card.marked[i][0] && card.marked[i][1] && card.marked[i][2] && card.marked[i][3] && card.marked[i][4]) ||
            (card.marked[0][i] && card.marked[1][i] && card.marked[2][i] && card.marked[3][i] && card.marked[4][i])) {
            return true;
        }
    }
    
    // Check diagonals
    if ((card.marked[0][0] && card.marked[1][1] && card.marked[2][2] && card.marked[3][3] && card.marked[4][4]) ||
        (card.marked[0][4] && card.marked[1][3] && card.marked[2][2] && card.marked[3][1] && card.marked[4][0])) {
        return true;
    }
    
    return false;
}

int drawNumber() {
    return rand() % MAX_NUMBER + 1;
}

void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = true;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    BingoCard playerCard;
    initializeBingoCard(&playerCard);
    
    printf("Oh, gather 'round, for a game of Bingo we shall play!\n");

    while (true) {
        displayBingoCard(playerCard);
        
        int drawnNumber = drawNumber();
        printf("\nA number doth appear: %d\n", drawnNumber);
        
        markNumber(&playerCard, drawnNumber);
        
        if (checkWin(playerCard)) {
            printf("Hark! Thou hast won the game of Bingo!\n");
            displayBingoCard(playerCard);
            break;
        }
        
        char choice;
        printf("Wouldst thou wish to continue? (y/n): ");
        scanf(" %c", &choice);
        if (choice == 'n') {
            printf("The game ends; thus fades the light.\n");
            break;
        }
    }
    
    printf("Farewell, dear players, till next we meet!\n");
    return 0;
}