//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 6 // You can change this to increase/decrease board size
#define TOTAL_PAIRS (MAX_SIZE * MAX_SIZE) / 2

// Function prototypes
void initializeBoard(char board[MAX_SIZE][MAX_SIZE], char cards[TOTAL_PAIRS]);
void shuffleCards(char cards[TOTAL_PAIRS]);
void printBoard(char board[MAX_SIZE][MAX_SIZE], int revealed[MAX_SIZE][MAX_SIZE]);
int isValidMove(int x, int y);
int checkForMatch(int revealed1, int revealed2);
void playGame(char board[MAX_SIZE][MAX_SIZE], char cards[TOTAL_PAIRS]);

int main() {
    char board[MAX_SIZE][MAX_SIZE];
    char cards[TOTAL_PAIRS] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L'};
    int revealed[MAX_SIZE][MAX_SIZE] = {0};
    
    srand((unsigned int)time(NULL));
    initializeBoard(board, cards);
    playGame(board, cards);
    
    return 0;
}

void initializeBoard(char board[MAX_SIZE][MAX_SIZE], char cards[TOTAL_PAIRS]) {
    shuffleCards(cards);
    
    for(int i = 0; i < MAX_SIZE; i++) {
        for(int j = 0; j < MAX_SIZE; j++) {
            board[i][j] = ' ';
        }
    }
    
    int index = 0;
    for(int i = 0; i < MAX_SIZE; i++) {
        for(int j = 0; j < MAX_SIZE; j++) {
            if (index < TOTAL_PAIRS) {
                board[i][j] = cards[index / 2];
                index++;
            }
        }
    }
}

void shuffleCards(char cards[TOTAL_PAIRS]) {
    for(int i = TOTAL_PAIRS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void printBoard(char board[MAX_SIZE][MAX_SIZE], int revealed[MAX_SIZE][MAX_SIZE]) {
    printf("Current Board:\n");
    for(int i = 0; i < MAX_SIZE; i++) {
        for(int j = 0; j < MAX_SIZE; j++) {
            if (revealed[i][j]) {
                printf("%c ", board[i][j]);
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

int isValidMove(int x, int y) {
    return x >= 0 && x < MAX_SIZE && y >= 0 && y < MAX_SIZE;
}

int checkForMatch(int revealed1, int revealed2) {
    return revealed1 == revealed2;
}

void playGame(char board[MAX_SIZE][MAX_SIZE], char cards[TOTAL_PAIRS]) {
    int revealed[MAX_SIZE][MAX_SIZE] = {0};
    int foundPairs = 0;
    int firstX, firstY, secondX, secondY;

    while (foundPairs < TOTAL_PAIRS) {
        printBoard(board, revealed);
        printf("Enter first card position (row col): ");
        scanf("%d %d", &firstX, &firstY);
        
        if (!isValidMove(firstX, firstY) || revealed[firstX][firstY]) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        revealed[firstX][firstY] = 1;
        printBoard(board, revealed);
        
        printf("Enter second card position (row col): ");
        scanf("%d %d", &secondX, &secondY);
        
        if (!isValidMove(secondX, secondY) || revealed[secondX][secondY]) {
            printf("Invalid move! Try again.\n");
            revealed[firstX][firstY] = 0; // Un-reveal the first card
            continue;
        }

        revealed[secondX][secondY] = 1;
        printBoard(board, revealed);
        
        if (board[firstX][firstY] == board[secondX][secondY]) {
            printf("You found a pair!\n");
            foundPairs += 2;
        } else {
            printf("Not a match!\n");
            revealed[firstX][firstY] = 0; // Un-reveal the first card
            revealed[secondX][secondY] = 0; // Un-reveal the second card
        }
    }
    
    printf("Congratulations! You've found all pairs!\n");
}