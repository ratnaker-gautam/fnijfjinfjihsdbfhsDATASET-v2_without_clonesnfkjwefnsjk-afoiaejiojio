//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

typedef struct {
    int number;
    bool marked;
} BingoCell;

typedef struct {
    BingoCell board[BINGO_SIZE][BINGO_SIZE];
    bool isWinner;
} BingoCard;

void initializeCard(BingoCard *card);
void printCard(const BingoCard *card);
bool markNumber(BingoCard *card, int number);
bool checkWinner(const BingoCard *card);
void randomizeNumbers(int *numbers, int size);
void playBingo();

int main() {
    srand(time(NULL));  // Seed random number generator
    playBingo();
    return 0;
}

void initializeCard(BingoCard *card) {
    int numbers[MAX_NUMBER];
    for (int i = 0; i < MAX_NUMBER; i++) {
        numbers[i] = i + 1;
    }
    randomizeNumbers(numbers, MAX_NUMBER);
    
    int index = 0;
    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (row == BINGO_SIZE / 2 && col == BINGO_SIZE / 2) {
                card->board[row][col].number = 0;  // Free space in the center
                card->board[row][col].marked = true;
                continue;
            }
            card->board[row][col].number = numbers[index++];
            card->board[row][col].marked = false;
        }
    }
    card->isWinner = false;
}

void printCard(const BingoCard *card) {
    printf("\nBingo Card:\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->board[row][col].marked) {
                printf("[X]\t");
            } else {
                printf("[%d]\t", card->board[row][col].number);
            }
        }
        printf("\n");
    }
}

bool markNumber(BingoCard *card, int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->board[row][col].number == number) {
                card->board[row][col].marked = true;
                return true;
            }
        }
    }
    return false;
}

bool checkWinner(const BingoCard *card) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card->board[i][0].marked && card->board[i][1].marked &&
             card->board[i][2].marked && card->board[i][3].marked &&
             card->board[i][4].marked) ||
            (card->board[0][i].marked && card->board[1][i].marked &&
             card->board[2][i].marked && card->board[3][i].marked &&
             card->board[4][i].marked)) {
            return true;
        }
    }
    
    // Check diagonals
    if ((card->board[0][0].marked && card->board[1][1].marked &&
         card->board[2][2].marked && card->board[3][3].marked &&
         card->board[4][4].marked) ||
        (card->board[0][4].marked && card->board[1][3].marked &&
         card->board[2][2].marked && card->board[3][1].marked &&
         card->board[4][0].marked)) {
        return true;
    }
    
    return false;
}

void randomizeNumbers(int *numbers, int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }
}

void playBingo() {
    BingoCard playerCard;
    initializeCard(&playerCard);
    int drawnNumbers[MAX_NUMBER] = {0};
    int numberCount = 0;
    
    printf("Welcome to Bingo!\n");
    
    while (!playerCard.isWinner && numberCount < MAX_NUMBER) {
        int drawnNumber = rand() % MAX_NUMBER + 1; // Draw a number from 1 to 75
        if (drawnNumbers[drawnNumber - 1] == 0) {  // Check if already drawn
            drawnNumbers[drawnNumber - 1] = 1; // Mark the number as drawn
            printf("Drawn Number: %d\n", drawnNumber);
            if (markNumber(&playerCard, drawnNumber)) {
                printf("Marked Number: %d\n", drawnNumber);
            } else {
                printf("Number %d not found on the card.\n", drawnNumber);
            }
            
            printCard(&playerCard);
            playerCard.isWinner = checkWinner(&playerCard);
            if (playerCard.isWinner) {
                printf("Bingo! You've won!\n");
            }
            numberCount++;
            if (numberCount == MAX_NUMBER) {
                printf("All numbers drawn. Game over!\n");
            }
        }
    }
}