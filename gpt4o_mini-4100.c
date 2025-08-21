//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

typedef struct {
    int board[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeCard(BingoCard *card) {
    int num;
    int used[MAX_NUM + 1] = {0};
    
    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (col == 2 && row == 2) {
                card->board[row][col] = 0; // Free space
                card->marked[row][col] = 1;
                continue;
            }

            do {
                num = rand() % (MAX_NUM) + 1;
            } while (used[num] || num < (col * 15) + 1 || num > (col + 1) * 15);
            
            used[num] = 1;
            card->board[row][col] = num;
            card->marked[row][col] = 0;
        }
    }
}

void printCard(BingoCard *card) {
    printf("Alas, thy Bingo Card awaits thee:\n");
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->marked[row][col]) {
                printf(" *  ");
            } else {
                printf("%2d  ", card->board[row][col]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

int checkWin(BingoCard *card) {
    // Check rows
    for (int row = 0; row < BINGO_SIZE; row++) {
        if (card->marked[row][0] && card->marked[row][1] &&
            card->marked[row][2] && card->marked[row][3] &&
            card->marked[row][4]) {
            return 1; // Win found in a row
        }
    }

    // Check columns
    for (int col = 0; col < BINGO_SIZE; col++) {
        if (card->marked[0][col] && card->marked[1][col] &&
            card->marked[2][col] && card->marked[3][col] &&
            card->marked[4][col]) {
            return 1; // Win found in a column
        }
    }

    // Check diagonals
    if (card->marked[0][0] && card->marked[1][1] &&
        card->marked[2][2] && card->marked[3][3] &&
        card->marked[4][4]) {
        return 1; // Diagonal win
    }

    if (card->marked[0][4] && card->marked[1][3] &&
        card->marked[2][2] && card->marked[3][1] &&
        card->marked[4][0]) {
        return 1; // Diagonal win
    }

    return 0; // No win found
}

int main() {
    srand(time(NULL));
    BingoCard card;
    int drawnNumbers[MAX_NUM + 1] = {0};
    int number, rounds = 1;

    initializeCard(&card);
    printCard(&card);
    
    printf("Hark! Let us draw the numbers of fate:\n");
    
    while (1) {
        number = rand() % MAX_NUM + 1;
        if (!drawnNumbers[number]) {
            drawnNumbers[number] = 1;
            printf("Number drawn: %2d\n", number);
            
            for (int row = 0; row < BINGO_SIZE; row++) {
                for (int col = 0; col < BINGO_SIZE; col++) {
                    if (card.board[row][col] == number) {
                        card.marked[row][col] = 1;
                    }
                }
            }

            printCard(&card);
            
            if (checkWin(&card)) {
                printf("Congratulations! Thine Bingo hath been achieved!\n");
                break;
            }
        }
        
        printf("\n--- Round %d ended ---\n", rounds++);
    }

    return 0;
}