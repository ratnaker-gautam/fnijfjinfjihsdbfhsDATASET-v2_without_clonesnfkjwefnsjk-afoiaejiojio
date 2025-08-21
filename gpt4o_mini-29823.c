//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printCard(int card[BINGO_SIZE][BINGO_SIZE]);
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number);
int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]);
void drawNumberAndPlay(int card[BINGO_SIZE][BINGO_SIZE]);
void shuffleArray(int *array, int size);

int main() {
    srand(time(NULL));
    int bingoCard[BINGO_SIZE][BINGO_SIZE] = {0};
    char playAgain;

    do {
        initializeCard(bingoCard);
        printCard(bingoCard);
        drawNumberAndPlay(bingoCard);
        
        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &playAgain);
    } while (playAgain == 'y' || playAgain == 'Y');

    return 0;
}

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[MAX_NUMBER] = {0};
    int index = 0, count = 0;

    // Initialize the Bingo card with random numbers
    for (int col = 0; col < BINGO_SIZE; col++) {
        int start = col * 15 + 1; // Start number for B I N G O columns
        int end = start + 14;

        while (count < BINGO_SIZE) {
            int randNum = (rand() % (end - start + 1)) + start;
            if (!numbers[randNum]) {
                numbers[randNum] = 1;
                card[count][col] = randNum;
                count++;
            }
        }
        count = 0; // Reset count for the next column
    }
    card[BINGO_SIZE / 2][BINGO_SIZE / 2] = 0; // Free space in the center
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nBINGO Card:\n");
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0)
                printf(" *  ");
            else
                printf("%-3d ", card[row][col]);
        }
        printf("\n");
    }
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark the number
                return;
            }
        }
    }
}

int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        int rowSum = 0;
        int colSum = 0;
        for (int col = 0; col < BINGO_SIZE; col++) {
            rowSum += card[row][col];
            colSum += card[col][row];
        }
        if (rowSum == 0 || colSum == 0) return 1; // Bingo found
    }

    int diag1Sum = 0, diag2Sum = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        diag1Sum += card[i][i];
        diag2Sum += card[i][BINGO_SIZE - 1 - i];
    }
    if (diag1Sum == 0 || diag2Sum == 0) return 1; // Bingo found

    return 0; // No Bingo
}

void drawNumberAndPlay(int card[BINGO_SIZE][BINGO_SIZE]) {
    int drawnNumbers[MAX_NUMBER] = {0};
    int drawnCount = 0;

    while (drawnCount < MAX_NUMBER) {
        int randNum = (rand() % MAX_NUMBER) + 1;
        if (!drawnNumbers[randNum]) {
            drawnNumbers[randNum] = 1;
            printf("Number drawn: %d\n", randNum);
            markNumber(card, randNum);
            printCard(card);
            if (checkBingo(card)) {
                printf("BINGO! You've won!\n");
                break;
            }
            drawnCount++;
            sleep(1); // Delay for dramatic effect
        }
    }
}