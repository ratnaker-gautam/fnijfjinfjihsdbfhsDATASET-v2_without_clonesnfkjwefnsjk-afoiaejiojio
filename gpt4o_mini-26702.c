//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define BINGO_SIZE 5

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printCard(int card[BINGO_SIZE][BINGO_SIZE]);
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number);
bool isWinningCard(int card[BINGO_SIZE][BINGO_SIZE]);
void drawNumber(int *number);

int main() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    int drawnNumber;
    char stopPlaying = 'n';

    printf("In the realm of love, let's play Bingo!\n");
    printf("This is your chance to find that special connection!\n");

    while (stopPlaying != 'y') {
        initializeCard(bingoCard);
        printf("\nYour Bingo Card:\n");
        printCard(bingoCard);
        
        while (true) {
            printf("\nDrawing a number...\n");
            drawNumber(&drawnNumber);
            printf("The number drawn is: %d\n", drawnNumber);
            markNumber(bingoCard, drawnNumber);
            
            printf("Your updated Bingo Card:\n");
            printCard(bingoCard);
            
            if (isWinningCard(bingoCard)) {
                printf("\nCongratulations! You have found love... I mean BINGO!\n");
                break;
            }

            printf("Do you want to continue playing? (y/n): ");
            scanf(" %c", &stopPlaying);
            if (stopPlaying == 'y') 
                break;
        }

        printf("Would you like to play another round? (y/n): ");
        scanf(" %c", &stopPlaying);
    }

    printf("Thank you for playing this romantic game of Bingo! It was a pleasure to play by your side.\n");
    return 0;
}

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int fillCount = 0;
    int numbers[BINGO_SIZE * BINGO_SIZE];

    for (int i = 0; i < BINGO_SIZE * BINGO_SIZE; i++) {
        numbers[i] = i + 1;
    }

    srand(time(0));
    
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            int index;
            do {
                index = rand() % (BINGO_SIZE * BINGO_SIZE);
            } while (numbers[index] == 0);
            card[i][j] = numbers[index];
            numbers[index] = 0;  // mark as used
        }
    }
    card[BINGO_SIZE / 2][BINGO_SIZE / 2] = 0; // free space
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0)
                printf(" * "); // mark the free space
            else
                printf("%3d ", card[i][j]);
        }
        printf("\n");
    }
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // mark the number as found
            }
        }
    }
}

bool isWinningCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0)
            return true; // win by row

        if (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0)
            return true; // win by column
    }

    // Check diagonals
    if (card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0)
        return true; // win by left diagonal

    if (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0)
        return true; // win by right diagonal

    return false; // no win
}

void drawNumber(int *number) {
    *number = (rand() % 75) + 1; // Numbers from 1 to 75
}