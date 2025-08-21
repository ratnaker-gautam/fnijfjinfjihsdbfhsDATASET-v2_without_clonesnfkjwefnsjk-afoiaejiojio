//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4  // This defines the dimensions of our grid

void initializeBoard(int board[SIZE][SIZE], int revealed[SIZE][SIZE]);
void shuffleCards(int cards[], int n);
void displayBoard(int board[SIZE][SIZE], int revealed[SIZE][SIZE]);
bool checkMatch(int board[SIZE][SIZE], int revealed[SIZE][SIZE], int x1, int y1, int x2, int y2);
void getCoordinate(int *x, int *y);
bool isCoordinateValid(int x, int y, int revealed[SIZE][SIZE]);
bool isGameWon(int revealed[SIZE][SIZE]);

int main() {
    int board[SIZE][SIZE];
    int revealed[SIZE][SIZE] = {0};  // 0 means hidden, 1 means revealed
    int totalPairs = (SIZE * SIZE) / 2;
    int cards[totalPairs * 2];

    // Fill cards with pairs
    for (int i = 0; i < totalPairs; i++) {
        cards[i] = i + 1;
        cards[i + totalPairs] = i + 1;
    }

    // Shuffle the cards
    shuffleCards(cards, totalPairs * 2);
    
    // Initialize the board with shuffled cards
    initializeBoard(board, revealed);

    bool gameWon = false;
    while (!gameWon) {
        int x1, y1, x2, y2;

        printf("Select the first card (row col): ");
        getCoordinate(&x1, &y1);
        revealed[x1][y1] = 1;  // Reveal first card
        displayBoard(board, revealed);
        
        printf("Select the second card (row col): ");
        getCoordinate(&x2, &y2);
        revealed[x2][y2] = 1;  // Reveal second card
        displayBoard(board, revealed);
        
        if (checkMatch(board, revealed, x1, y1, x2, y2)) {
            printf("It's a match!\n");
        } else {
            printf("Not a match, try again!\n");
            revealed[x1][y1] = 0;  // Hide first card again
            revealed[x2][y2] = 0;  // Hide second card again
        }
        
        gameWon = isGameWon(revealed);
    }

    printf("Congratulations! You've matched all pairs!\n");
    return 0;
}

void initializeBoard(int board[SIZE][SIZE], int revealed[SIZE][SIZE]) {
    int index = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = index < (SIZE * SIZE / 2) ? index + 1 : -1; // -1 will represent 'empty' positions
            index++;
        }
    }
}

void shuffleCards(int cards[], int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void displayBoard(int board[SIZE][SIZE], int revealed[SIZE][SIZE]) {
    printf("\nCurrent State of the Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf(" %d ", board[i][j]);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
}

bool checkMatch(int board[SIZE][SIZE], int revealed[SIZE][SIZE], int x1, int y1, int x2, int y2) {
    return (board[x1][y1] == board[x2][y2]);
}

void getCoordinate(int *x, int *y) {
    while (true) {
        scanf("%d %d", x, y);
        if (*x >= 0 && *x < SIZE && *y >= 0 && *y < SIZE) {
            break;
        }
        printf("Invalid coordinates. Please enter valid row and column (0-%d): ", SIZE - 1);
    }
}

bool isGameWon(int revealed[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j] == 0) {
                return false; // Game won only if all cards are revealed
            }
        }
    }
    return true;
}