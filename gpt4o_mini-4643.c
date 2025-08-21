//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

typedef struct {
    int board[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
} BingoBoard;

void initializeBoard(BingoBoard *bingo) {
    // Seed random number generator
    srand(time(NULL));
    
    // Fill board with unique numbers within specified range
    int numCount = 0;
    int num;
    
    while(numCount < BINGO_SIZE * BINGO_SIZE) {
        num = (rand() % MAX_NUMBER) + 1;
        
        // Ensure the number is unique
        bool isUnique = true;
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (bingo->board[i][j] == num) {
                    isUnique = false;
                    break;
                }
            }
            if (!isUnique) break;
        }

        // If unique, add to the board
        if (isUnique) {
            bingo->board[numCount / BINGO_SIZE][numCount % BINGO_SIZE] = num;
            bingo->marked[numCount / BINGO_SIZE][numCount % BINGO_SIZE] = false;
            numCount++;
        }
    }
}

void printBoard(BingoBoard *bingo) {
    printf("\nBingo Board:\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingo->marked[i][j]) {
                printf("[X] ");
            } else {
                printf("[%d] ", bingo->board[i][j]);
            }
        }
        printf("\n");
    }
}

bool checkWin(BingoBoard *bingo) {
    // Check rows and columns for a win
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((bingo->marked[i][0] && bingo->marked[i][1] && bingo->marked[i][2] && bingo->marked[i][3] && bingo->marked[i][4]) ||
            (bingo->marked[0][i] && bingo->marked[1][i] && bingo->marked[2][i] && bingo->marked[3][i] && bingo->marked[4][i])) {
            return true;
        }
    }
    
    // Check diagonals for a win
    if ((bingo->marked[0][0] && bingo->marked[1][1] && bingo->marked[2][2] && bingo->marked[3][3] && bingo->marked[4][4]) ||
        (bingo->marked[0][4] && bingo->marked[1][3] && bingo->marked[2][2] && bingo->marked[3][1] && bingo->marked[4][0])) {
        return true;
    }

    return false;
}

void markNumber(BingoBoard *bingo, int num) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingo->board[i][j] == num) {
                bingo->marked[i][j] = true;
            }
        }
    }
}

int main() {
    BingoBoard myBingoBoard = {{{0}}, {{false}}};
    initializeBoard(&myBingoBoard);
    
    int input;
    bool playing = true;
    
    printf("=== Welcome to the Post-Apocalyptic Bingo! ===\n");
    printf("Survivors gather to reclaim their lost fortunes...\n\n");
    
    while (playing) {
        printBoard(&myBingoBoard);
        printf("Enter a number to mark (1-75) or -1 to quit: ");
        scanf("%d", &input);
        
        if (input == -1) {
            playing = false;
            break;
        }
        
        if (input < 1 || input > 75) {
            printf("Invalid number! Enter again.\n");
            continue;
        }
        
        markNumber(&myBingoBoard, input);
        
        if (checkWin(&myBingoBoard)) {
            printBoard(&myBingoBoard);
            printf("Bingo! You have emerged victorious amidst the ruins!\n");
            playing = false;
        }
    }
    
    printf("Thanks for playing in this forsaken world.\n");
    return 0;
}