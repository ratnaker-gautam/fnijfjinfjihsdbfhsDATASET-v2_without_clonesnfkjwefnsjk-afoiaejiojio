//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define SIZE 4 // Size of the board (4x4)
#define TOTAL_CARDS (SIZE * SIZE)

// Function prototypes
void initializeBoard(char board[SIZE][SIZE], char pairs[TOTAL_CARDS]);
void shuffleCards(char cards[TOTAL_CARDS]);
void printBoard(char board[SIZE][SIZE], int revealed[SIZE][SIZE]);
int isMatched(int revealed[SIZE][SIZE]);
void clearScreen();

int main() {
    char board[SIZE][SIZE];
    char cards[TOTAL_CARDS] = {'A', 'A', 'B', 'B', 'C', 'C', 'D', 'D', 'E', 'E', 'F', 'F', 'G', 'G', 'H', 'H'};
    int revealed[SIZE][SIZE] = {0};
    
    initializeBoard(board, cards);
    
    int attempts = 0;
    
    while (!isMatched(revealed)) {
        clearScreen();
        printBoard(board, revealed);
        
        int firstCard, secondCard;
        printf("Pick the first card (1-16): ");
        scanf("%d", &firstCard);
        firstCard--; // Convert to 0-indexed
        
        if (revealed[firstCard / SIZE][firstCard % SIZE]) {
            printf("Card already revealed!\n");
            sleep(1);
            continue;
        }
        
        revealed[firstCard / SIZE][firstCard % SIZE] = 1;
        clearScreen();
        printBoard(board, revealed);
        
        printf("Pick the second card (1-16): ");
        scanf("%d", &secondCard);
        secondCard--; // Convert to 0-indexed
        
        if (firstCard == secondCard) {
            printf("You picked the same card!\n");
            sleep(1);
            revealed[firstCard / SIZE][firstCard % SIZE] = 0; // Hide it again
            continue;
        }
        
        revealed[secondCard / SIZE][secondCard % SIZE] = 1;
        clearScreen();
        printBoard(board, revealed);
        
        if (board[firstCard / SIZE][firstCard % SIZE] == board[secondCard / SIZE][secondCard % SIZE]) {
            printf("Match found!\n");
        } else {
            printf("No match, try again!\n");
            sleep(2);
            revealed[firstCard / SIZE][firstCard % SIZE] = 0; // Hide first card
            revealed[secondCard / SIZE][secondCard % SIZE] = 0; // Hide second card
        }
        
        attempts++;
    }
    
    clearScreen();
    printBoard(board, revealed);
    printf("Congratulations! You've matched all pairs in %d attempts!\n", attempts);
    
    return 0;
}

void initializeBoard(char board[SIZE][SIZE], char pairs[TOTAL_CARDS]) {
    shuffleCards(pairs);
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            board[i][j] = pairs[i * SIZE + j];
        }
    }
}

void shuffleCards(char cards[TOTAL_CARDS]) {
    srand(time(NULL));
    for (int i = 0; i < TOTAL_CARDS; ++i) {
        int j = rand() % TOTAL_CARDS;
        char temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void printBoard(char board[SIZE][SIZE], int revealed[SIZE][SIZE]) {
    printf("  "); 
    for (int i = 0; i < SIZE; i++)
        printf("%2d ", i + 1);
    printf("\n");
    
    for (int i = 0; i < SIZE; i++) {
        printf("%2d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j])
                printf("%2c ", board[i][j]);
            else
                printf(" * ");
        }
        printf("\n");
    }
}

int isMatched(int revealed[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (!revealed[i][j])
                return 0; // Return false if there are unrevealed cards
    return 1; // All cards are matched
}

void clearScreen() {
    // ANSI escape code to clear the screen on Linux
    printf("\033[H\033[J");
}