//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printCard(int card[BINGO_SIZE][BINGO_SIZE]);
void drawNumber(int *drawnNumbers, int *count);
int checkWin(int card[BINGO_SIZE][BINGO_SIZE], int drawnNumbers[MAX_NUMBER]);
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number);

int main() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    int drawnNumbers[MAX_NUMBER] = {0};
    int drawCount = 0;

    srand(time(NULL)); // Seed the rand function
    initializeCard(bingoCard);

    printf("Welcome to the Bingo Game!\n");
    printf("Your Bingo Card:\n");
    printCard(bingoCard);

    while (1) {
        printf("\nPress Enter to draw a number or type 'q' to quit: ");
        char choice = getchar();
        getchar(); // To consume the newline
        if (choice == 'q' || choice == 'Q') {
            printf("Thank you for playing! Goodbye!\n");
            break;
        }
        drawNumber(drawnNumbers, &drawCount);
        printf("Drawn Numbers: ");
        for (int i = 0; i < drawCount; i++) {
            printf("%d ", drawnNumbers[i]);
        }
        printf("\n");

        if (checkWin(bingoCard, drawnNumbers)) {
            printf("Bingo! You've won!\n");
            break;
        }
    }
    return 0;
}

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int rangeStart, rangeEnd;
    for (int col = 0; col < BINGO_SIZE; col++) {
        rangeStart = col * 15 + 1;
        rangeEnd = rangeStart + 14;
        int numbersInColumn[15] = {0}; // To track numbers chosen for the column

        for (int row = 0; row < BINGO_SIZE; row++) {
            int randomNum;
            int found;
            do {
                found = 0;
                randomNum = rangeStart + rand() % (rangeEnd - rangeStart + 1);
                if (numbersInColumn[randomNum - rangeStart] == 0) {
                    numbersInColumn[randomNum - rangeStart] = 1;
                    found = 1;
                }
            } while (!found);
            card[row][col] = randomNum;
        }
    }
    card[2][2] = 0; // Free space in the center
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[row][col]);
            }
        }
        printf("\n");
    }
}

void drawNumber(int *drawnNumbers, int *count) {
    int num;
    int found;
    do {
        found = 0;
        num = rand() % MAX_NUMBER + 1;
        for (int i = 0; i < *count; i++) {
            if (drawnNumbers[i] == num) {
                found = 1;
                break;
            }
        }
    } while (found);
    drawnNumbers[*count] = num;
    (*count)++;
    printf("Number drawn: %d\n", num);
    markNumber(drawnNumbers, num);
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0;
            }
        }
    }
}

int checkWin(int card[BINGO_SIZE][BINGO_SIZE], int drawnNumbers[MAX_NUMBER]) {
    // Check rows and columns for a win
    for (int i = 0; i < BINGO_SIZE; i++) {
        int rowWin = 1, colWin = 1;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] != 0) {
                rowWin = 0;
            }
            if (card[j][i] != 0) {
                colWin = 0;
            }
        }
        if (rowWin || colWin) {
            return 1;
        }
    }
    // Check diagonals for a win
    int diagWin1 = 1, diagWin2 = 1;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) {
            diagWin1 = 0;
        }
        if (card[i][BINGO_SIZE - 1 - i] != 0) {
            diagWin2 = 0;
        }
    }
    return diagWin1 || diagWin2;
}