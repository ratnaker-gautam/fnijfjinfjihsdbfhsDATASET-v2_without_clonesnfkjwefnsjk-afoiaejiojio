//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4 // Size for the grid (4x4)

void initializeBoard(int board[SIZE][SIZE]);
void shuffleBoard(int board[SIZE][SIZE]);
void printBoard(int board[SIZE][SIZE], bool revealed[SIZE][SIZE]);
bool checkMatch(int board[SIZE][SIZE], int firstX, int firstY, int secondX, int secondY);
bool isGameWon(bool revealed[SIZE][SIZE]);

int main() {
    int board[SIZE][SIZE];
    bool revealed[SIZE][SIZE] = {false};
    
    srand(time(NULL)); // Seed random number generator
    initializeBoard(board);
    shuffleBoard(board);

    int firstX, firstY, secondX, secondY;

    while (!isGameWon(revealed)) {
        printBoard(board, revealed);

        printf("Pick first card (row and column): ");
        scanf("%d %d", &firstX, &firstY);
        firstX--; firstY--; // Adjust for 0-indexing

        if (revealed[firstX][firstY]) {
            printf("Card already revealed! Please pick another.\n");
            continue;
        }

        revealed[firstX][firstY] = true;
        printBoard(board, revealed);
        
        printf("Pick second card (row and column): ");
        scanf("%d %d", &secondX, &secondY);
        secondX--; secondY--;

        if (firstX == secondX && firstY == secondY) {
            printf("You picked the same card! Try again.\n");
            revealed[firstX][firstY] = false;
            continue;
        }

        revealed[secondX][secondY] = true;
        printBoard(board, revealed);

        if (!checkMatch(board, firstX, firstY, secondX, secondY)) {
            printf("Not a match! Cards will be hidden again.\n");
            revealed[firstX][firstY] = false;
            revealed[secondX][secondY] = false;
        } else {
            printf("Match found!\n");
        }

        printf("\n");
    }

    printf("Congratulations! You've matched all the cards!\n");
    return 0;
}

void initializeBoard(int board[SIZE][SIZE]) {
    int numPairs = (SIZE * SIZE) / 2;
    int nums[SIZE * SIZE];

    for (int i = 0; i < numPairs; i++) {
        nums[i * 2] = i + 1;
        nums[i * 2 + 1] = i + 1;
    }

    for (int i = 0; i < SIZE * SIZE; i++) {
        board[i / SIZE][i % SIZE] = nums[i];
    }
}

void shuffleBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE * SIZE; i++) {
        int j = rand() % (SIZE * SIZE);
        int temp = board[i / SIZE][i % SIZE];
        board[i / SIZE][i % SIZE] = board[j / SIZE][j % SIZE];
        board[j / SIZE][j % SIZE] = temp;
    }
}

void printBoard(int board[SIZE][SIZE], bool revealed[SIZE][SIZE]) {
    printf("Memory Game Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf("%2d ", board[i][j]);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
}

bool checkMatch(int board[SIZE][SIZE], int firstX, int firstY, int secondX, int secondY) {
    return board[firstX][firstY] == board[secondX][secondY];
}

bool isGameWon(bool revealed[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (!revealed[i][j]) {
                return false;
            }
        }
    }
    return true;
}