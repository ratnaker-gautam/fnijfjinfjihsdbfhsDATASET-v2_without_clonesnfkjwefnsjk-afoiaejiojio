//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4  // The size of the game board (4x4)
#define NUM_PAIRS (SIZE * SIZE / 2)

void initializeBoard(char board[SIZE][SIZE], char revealed[SIZE][SIZE]);
void placeCards(char board[SIZE][SIZE]);
void printBoard(char revealed[SIZE][SIZE]);
bool inputToCoordinates(int *x, int *y);
bool checkMatch(char board[SIZE][SIZE], char first, char second);
void playGame();

int main() {
    printf("Welcome to the Memory Game!\n");
    playGame();
    printf("Thank you for playing!\n");
    return 0;
}

void initializeBoard(char board[SIZE][SIZE], char revealed[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
            revealed[i][j] = '.';
        }
    }
}

void placeCards(char board[SIZE][SIZE]) {
    char card = 'A';
    int pairsPlaced = 0;
    while (pairsPlaced < NUM_PAIRS) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (board[x][y] == 0) {
            board[x][y] = card;
            pairsPlaced++;

            // Place the pair
            int xPair, yPair;
            do {
                xPair = rand() % SIZE;
                yPair = rand() % SIZE;
            } while (board[xPair][yPair] != 0);
            board[xPair][yPair] = card;
            card++;
        }
    }
}

void printBoard(char revealed[SIZE][SIZE]) {
    printf("Current Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", revealed[i][j]);
        }
        printf("\n");
    }
}

bool inputToCoordinates(int *x, int *y) {
    printf("Enter coordinates (row and column) (0 to %d): ", SIZE - 1);
    if (scanf("%d %d", x, y) != 2 || *x < 0 || *x >= SIZE || *y < 0 || *y >= SIZE) {
        printf("Invalid input! Please enter numbers in the range.\n");
        while (getchar() != '\n'); // clear input buffer
        return false;
    }
    return true;
}

bool checkMatch(char board[SIZE][SIZE], char first, char second) {
    return first == second;
}

void playGame() {
    char board[SIZE][SIZE], revealed[SIZE][SIZE];
    int turns = 0;
    bool gameWon = false;

    srand(time(NULL)); // Seed random number generator
    initializeBoard(board, revealed);
    placeCards(board);

    while (!gameWon) {
        printBoard(revealed);
        int x1, y1, x2, y2;

        // First pick
        do {
            if (!inputToCoordinates(&x1, &y1) || revealed[x1][y1] != '.') continue;
            revealed[x1][y1] = board[x1][y1];
            printBoard(revealed);
            turns++;
            break;
        } while (true);

        // Second pick
        do {
            if (!inputToCoordinates(&x2, &y2) || revealed[x2][y2] != '.') continue;
            revealed[x2][y2] = board[x2][y2];
            printBoard(revealed);
            break;
        } while (true);
        
        // Check for a match
        if (checkMatch(board, board[x1][y1], board[x2][y2])) {
            printf("It's a match! Great job!\n");
        } else {
            printf("Not a match! Keep trying...\n");
            revealed[x1][y1] = revealed[x2][y2] = '.';
        }

        // Check for win condition
        gameWon = true;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (revealed[i][j] == '.') {
                    gameWon = false;
                }
            }
        }
    }

    printBoard(revealed);
    printf("Congratulations! You found all the pairs in %d turns!\n", turns);
}