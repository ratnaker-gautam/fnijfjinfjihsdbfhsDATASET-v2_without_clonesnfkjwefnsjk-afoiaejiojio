//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: relaxed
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
    int num, i, j;
    bool used[MAX_NUMBER + 1] = { false };
    
    for (j = 0; j < BINGO_SIZE; j++) {
        for (i = 0; i < BINGO_SIZE; i++) {
            do {
                num = (j * 15) + (rand() % 15) + 1; // B: 1-15, I: 16-30, N: 31-45, G: 46-60, O: 61-75
            } while (used[num]);
            card->card[i][j] = num;
            used[num] = true;
            card->marked[i][j] = false; // Initially not marked
        }
    }
    
    // Set the center space to "free"
    card->marked[2][2] = true;
}

void printCard(BingoCard *card) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->marked[i][j]) {
                printf(" *  ");
            } else {
                printf("%-3d ", card->card[i][j]);
            }

        }
        printf("\n");
    }
    printf("\n");
}

bool checkWin(BingoCard *card) {
    // Check rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool rowWin = true;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (!card->marked[i][j]) {
                rowWin = false;
                break;
            }
        }
        if (rowWin) return true;
    }

    // Check columns
    for (int j = 0; j < BINGO_SIZE; j++) {
        bool colWin = true;
        for (int i = 0; i < BINGO_SIZE; i++) {
            if (!card->marked[i][j]) {
                colWin = false;
                break;
            }
        }
        if (colWin) return true;
    }

    // Check diagonals
    bool diagWin1 = true, diagWin2 = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!card->marked[i][i]) {
            diagWin1 = false;
        }
        if (!card->marked[i][BINGO_SIZE - 1 - i]) {
            diagWin2 = false;
        }
    }
    
    return diagWin1 || diagWin2;
}

void playBingo() {
    BingoCard playerCard;
    initializeCard(&playerCard);
    int callNumber;
    char playAgain;
    
    printf("Welcome to Bingo!\n");
    printCard(&playerCard);

    do {
        callNumber = rand() % MAX_NUMBER + 1;
        printf("Number drawn: %d\n", callNumber);
        
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (playerCard.card[i][j] == callNumber) {
                    playerCard.marked[i][j] = true;
                }
            }
        }
        
        printCard(&playerCard);
        
        if (checkWin(&playerCard)) {
            printf("Congratulations! You've won Bingo!\n");
            break;
        }
        
        printf("Would you like to continue drawing numbers? (y/n): ");
        scanf(" %c", &playAgain);
    } while (playAgain == 'y' || playAgain == 'Y');
    
    printf("Thank you for playing Bingo!\n");
}

int main() {
    srand(time(NULL));
    playBingo();
    return 0;
}