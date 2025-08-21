//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5
#define MAX_NUMBER 75

typedef struct {
    int board[SIZE][SIZE];
    bool marked[SIZE][SIZE];
} BingoBoard;

void initializeBingoBoard(BingoBoard* bBoard) {
    int numbers[MAX_NUMBER] = {0};
    int count = 0;

    while (count < SIZE * SIZE) {
        int num = rand() % MAX_NUMBER + 1;
        if (numbers[num - 1] == 0) {
            numbers[num - 1] = 1;
            bBoard->board[count / SIZE][count % SIZE] = num;
            bBoard->marked[count / SIZE][count % SIZE] = false;
            count++;
        }
    }
}

void printBingoBoard(BingoBoard* bBoard) {
    printf("BINGO BOARD:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (bBoard->marked[i][j]) {
                printf("[%2d] ", bBoard->board[i][j]);
            } else {
                printf(" %2d  ", bBoard->board[i][j]);
            }
        }
        printf("\n");
    }
}

void markNumber(BingoBoard* bBoard, int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (bBoard->board[i][j] == number) {
                bBoard->marked[i][j] = true;
            }
        }
    }
}

bool checkBingo(BingoBoard* bBoard) {
    for (int i = 0; i < SIZE; i++) {
        if (bBoard->marked[i][0] && bBoard->marked[i][1] && bBoard->marked[i][2] && 
            bBoard->marked[i][3] && bBoard->marked[i][4]) return true;  // Row check
        if (bBoard->marked[0][i] && bBoard->marked[1][i] && bBoard->marked[2][i] &&
            bBoard->marked[3][i] && bBoard->marked[4][i]) return true;  // Column check
    }
    if (bBoard->marked[0][0] && bBoard->marked[1][1] && bBoard->marked[2][2] &&
        bBoard->marked[3][3] && bBoard->marked[4][4]) return true;      // Diagonal check
    if (bBoard->marked[0][4] && bBoard->marked[1][3] && bBoard->marked[2][2] &&
        bBoard->marked[3][1] && bBoard->marked[4][0]) return true;      // Anti-Diagonal check
    return false;
}

void shuffleAndDraw(int* drawnNumbers, int* currentIndex) {
    int drawnNumber;
    bool drawn = false;
    while(!drawn) {
        drawnNumber = rand() % MAX_NUMBER + 1;
        if (drawnNumbers[drawnNumber - 1] == 0) {
            drawnNumbers[drawnNumber - 1] = 1; // Mark as drawn
            *currentIndex += 1;
            drawn = true;
        }
    }
    printf("Drawn number: %d\n", drawnNumber);
}

int main() {
    srand(time(NULL));
    BingoBoard myBoard;
    initializeBingoBoard(&myBoard);

    int drawnNumbers[MAX_NUMBER] = {0};
    int currentIndex = 0;
    
    printf("Welcome to Sherlock Holmes' Bingo Room!\n");
    
    bool bingo = false;
    while (!bingo && currentIndex < MAX_NUMBER) {
        printBingoBoard(&myBoard);
        char choice;
        printf("Do you want to draw a number (y/n)? ");
        scanf(" %c", &choice);
        
        if (choice == 'y' || choice == 'Y') {
            shuffleAndDraw(drawnNumbers, &currentIndex);
            markNumber(&myBoard, drawnNumbers[currentIndex - 1] + 1);
            bingo = checkBingo(&myBoard);
        }
    }

    if (bingo) {
        printf("BINGO! You've solved the case.\n");
    } else {
        printf("Unraveled all numbers but no BINGO. Better luck next time, Watson!\n");
    }
    
    return 0;
}