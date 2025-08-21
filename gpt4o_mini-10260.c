//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeBingoCard(BingoCard *card);
void printBingoCard(const BingoCard *card);
int checkWinner(const BingoCard *card);
void drawNumber(int *drawnNumbers, int *lastNumber);
void markCard(BingoCard *card, int number);
void playBingo();

int main() {
    srand(time(NULL));  // Seed the random number generator
    playBingo();
    return 0;
}

void initializeBingoCard(BingoCard *card) {
    int columns[BINGO_SIZE][15] = {0};  // Each column has numbers ranging from 1-15

    // Set column boundaries for Bingo game
    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int i = 0; i < 15; i++) {
            columns[col][i] = (col * 15) + i + 1;
        }
        // Shuffle numbers in that column
        for (int i = 0; i < 15; i++) {
            int j = rand() % 15;
            int temp = columns[col][i];
            columns[col][i] = columns[col][j];
            columns[col][j] = temp;
        }
        // Pick 5 unique numbers from each column
        for (int row = 0; row < BINGO_SIZE; row++) {
            card->numbers[row][col] = columns[col][row];
            card->marked[row][col] = 0;  // Initialize marked positions to 0
        }
    }
    card->marked[2][2] = 1;  // Free space in the center
}

void printBingoCard(const BingoCard *card) {
    const char *header[] = { "B", "I", "N", "G", "O" };
    printf("\n");
    for (int col = 0; col < BINGO_SIZE; col++) {
        printf("%s ", header[col]);
    }
    printf("\n-------------------------\n");

    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->marked[row][col]) {
                printf("[*] ");
            } else {
                printf("[%02d] ", card->numbers[row][col]);
            }
        }
        printf("\n");
    }
}

int checkWinner(const BingoCard *card) {
    // Check rows and columns for a win
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card->marked[i][0] && card->marked[i][1] && card->marked[i][2] &&
             card->marked[i][3] && card->marked[i][4]) ||
            (card->marked[0][i] && card->marked[1][i] && card->marked[2][i] &&
             card->marked[3][i] && card->marked[4][i])) {
            return 1;  // Winner found
        }
    }
    // Check diagonals
    if ((card->marked[0][0] && card->marked[1][1] && 
         card->marked[2][2] && card->marked[3][3] && 
         card->marked[4][4]) ||
        (card->marked[0][4] && card->marked[1][3] && 
         card->marked[2][2] && card->marked[3][1] && 
         card->marked[4][0])) {
        return 1;  // Winner found
    }
    return 0;  // No winner
}

void drawNumber(int *drawnNumbers, int *lastNumber) {
    do {
        *lastNumber = rand() % MAX_NUMBER + 1; // Draw a number between 1-75
    } while (drawnNumbers[*lastNumber - 1]);  // Ensure it hasn't been drawn before
    drawnNumbers[*lastNumber - 1] = 1;  // Mark it as drawn
}

void markCard(BingoCard *card, int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->numbers[row][col] == number) {
                card->marked[row][col] = 1; // Mark the number on the card
            }
        }
    }
}

void playBingo() {
    BingoCard playerCard;
    initializeBingoCard(&playerCard);
    int drawnNumbers[MAX_NUMBER] = {0};
    int lastNumber = 0;

    printf("Your Bingo Card:\n");
    printBingoCard(&playerCard);
    
    while (1) {
        drawNumber(drawnNumbers, &lastNumber);
        printf("Number Drawn: %d\n", lastNumber);
        markCard(&playerCard, lastNumber);
        printBingoCard(&playerCard);
        
        if (checkWinner(&playerCard)) {
            printf("BINGO! You've won!\n");
            break;
        }
    }
}