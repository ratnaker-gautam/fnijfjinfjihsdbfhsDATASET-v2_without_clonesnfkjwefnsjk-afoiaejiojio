//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Structure to represent the Bingo card
typedef struct {
    int card[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

// Function declarations
void initializeCard(BingoCard *bingoCard);
void printCard(BingoCard bingoCard);
void markNumber(BingoCard *bingoCard, int number);
int checkBingo(BingoCard bingoCard);
void drawNumber(int *drawnNumbers, int *uniqueCount, int *number);
void announceWinner(int winner);

int main() {
    srand(time(NULL)); // Seed for randomness
    BingoCard playerCard;
    int drawnNumbers[MAX_NUMBER] = {0};
    int uniqueDrawnCount = 0;
    int number;
    
    initializeCard(&playerCard); // Initialize Bingo card
    printf("Your Bingo Card:\n");
    printCard(playerCard);
    
    while (1) {
        drawNumber(drawnNumbers, &uniqueDrawnCount, &number);
        printf("Number drawn: %d\n", number);
        markNumber(&playerCard, number);
        printCard(playerCard);

        if (checkBingo(playerCard)) {
            announceWinner(1);
            break;
        }
    }

    return 0;
}

// Function to initialize the Bingo card with unique random numbers
void initializeCard(BingoCard *bingoCard) {
    int numbers[MAX_NUMBER] = {0};
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            int number;
            do {
                number = (rand() % MAX_NUMBER) + 1;
            } while (numbers[number - 1]);
            numbers[number - 1] = 1;
            bingoCard->card[i][j] = number;
            bingoCard->marked[i][j] = 0; // Marking initially set to 0
        }
    }
    bingoCard->marked[BINGO_SIZE / 2][BINGO_SIZE / 2] = 1; // Free space
}

// Function to print the Bingo card
void printCard(BingoCard bingoCard) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingoCard.marked[i][j]) {
                printf("[*%2d] ", bingoCard.card[i][j]);
            } else {
                printf(" %2d  ", bingoCard.card[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to mark the number on the Bingo card
void markNumber(BingoCard *bingoCard, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingoCard->card[i][j] == number) {
                bingoCard->marked[i][j] = 1; 
                printf("Marked number %d on the card!\n", number);
            }
        }
    }
}

// Function to check if there is Bingo
int checkBingo(BingoCard bingoCard) {
    // Check rows and columns for Bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        int rowCheck = 1;
        int colCheck = 1;
        for (int j = 0; j < BINGO_SIZE; j++) {
            rowCheck &= bingoCard.marked[i][j];
            colCheck &= bingoCard.marked[j][i];
        }
        if (rowCheck || colCheck) {
            return 1; // Bingo found
        }
    }

    // Check diagonals for Bingo
    int diagCheck1 = 1; 
    int diagCheck2 = 1; 
    for (int i = 0; i < BINGO_SIZE; i++) {
        diagCheck1 &= bingoCard.marked[i][i];
        diagCheck2 &= bingoCard.marked[i][BINGO_SIZE - 1 - i];
    }
    return diagCheck1 || diagCheck2; // Return, whether Bingo was found in diagonals
}

// Function to draw a number
void drawNumber(int *drawnNumbers, int *uniqueCount, int *number) {
    do {
        *number = (rand() % MAX_NUMBER) + 1;
    } while (drawnNumbers[*number - 1]); // Ensure unique numbers
    drawnNumbers[*number - 1] = 1;
    (*uniqueCount)++;
}

// Function to announce the Bingo winner
void announceWinner(int winner) {
    if (winner) {
        printf("Bingo! You win!\n");
    } else {
        printf("Better luck next time!\n");
    }
}