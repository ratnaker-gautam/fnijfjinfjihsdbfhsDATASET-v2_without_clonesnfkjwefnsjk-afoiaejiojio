//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 4 // 4x4 grid
#define TOTAL_PAIRS (SIZE * SIZE) / 2

typedef struct {
    char value;
    int revealed;
} Card;

void initializeCards(Card cards[SIZE][SIZE]);
void shuffleCards(Card cards[SIZE][SIZE]);
void printGrid(Card cards[SIZE][SIZE]);
int checkWin(Card cards[SIZE][SIZE]);
void flipCard(Card cards[SIZE][SIZE], int row, int col);
void playGame(Card cards[SIZE][SIZE]);

int main() {
    Card cards[SIZE][SIZE];
    initializeCards(cards);
    shuffleCards(cards);
    playGame(cards);
    return 0;
}

void initializeCards(Card cards[SIZE][SIZE]) {
    char values[TOTAL_PAIRS];
    for (int i = 0; i < TOTAL_PAIRS; i++) {
        values[i] = 'A' + i; // Assign letters A, B, C, ...
    }

    // Two of each value for the pairs
    for (int i = 0; i < TOTAL_PAIRS; i++) {
        cards[i / SIZE][i % SIZE].value = values[i];
        cards[i / SIZE][i % SIZE].revealed = 0; // Not revealed initially
    }
}

void shuffleCards(Card cards[SIZE][SIZE]) {
    srand(time(NULL));
    for (int i = SIZE * SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = cards[i / SIZE][i % SIZE];
        cards[i / SIZE][i % SIZE] = cards[j / SIZE][j % SIZE];
        cards[j / SIZE][j % SIZE] = temp;
    }
}

void printGrid(Card cards[SIZE][SIZE]) {
    printf("\nCurrent Board:\n");
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (cards[r][c].revealed) {
                printf("[%c] ", cards[r][c].value);
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
}

int checkWin(Card cards[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (!cards[r][c].revealed) {
                return 0; // Game not yet won
            }
        }
    }
    return 1; // All cards revealed, game won
}

void flipCard(Card cards[SIZE][SIZE], int row, int col) {
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE) {
        cards[row][col].revealed = 1; // Flip the card
    }
}

void playGame(Card cards[SIZE][SIZE]) {
    int row1, col1, row2, col2;
    while (!checkWin(cards)) {
        printGrid(cards);
        printf("Enter row and column for first card (e.g., 1 2): ");
        scanf("%d %d", &row1, &col1);
        flipCard(cards, row1, col1);
        printGrid(cards);

        printf("Enter row and column for second card (e.g., 1 2): ");
        scanf("%d %d", &row2, &col2);
        flipCard(cards, row2, col2);
        printGrid(cards);

        if (cards[row1][col1].value == cards[row2][col2].value) {
            printf("You found a pair!\n");
        } else {
            printf("Not a pair! Try again.\n");
            // Unflip the cards
            cards[row1][col1].revealed = 0;
            cards[row2][col2].revealed = 0;
        }

        printf("Press Enter to continue...\n");
        while (getchar() != '\n'); // Wait for the user to press Enter
        getchar(); // Clear the input buffer
    }
    printf("Congratulations! You've found all pairs!\n");
}