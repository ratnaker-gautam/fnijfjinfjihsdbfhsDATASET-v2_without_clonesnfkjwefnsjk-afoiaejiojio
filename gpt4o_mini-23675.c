//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int col_start[] = {1, 16, 31, 46, 61};
    int col_end[] = {15, 30, 45, 60, 75};

    for (int col = 0; col < BINGO_SIZE; col++) {
        int numbers[BINGO_SIZE];

        // Generate unique numbers for each column
        for (int i = 0; i < BINGO_SIZE; i++) {
            int num;
            int unique;
            do {
                unique = 1;
                num = rand() % (col_end[col] - col_start[col] + 1) + col_start[col];
                for (int j = 0; j < i; j++) {
                    if (numbers[j] == num) {
                        unique = 0;
                        break;
                    }
                }
            } while (!unique);
            numbers[i] = num;
        }

        // Assign the numbers to the card
        for (int i = 0; i < BINGO_SIZE; i++) {
            card[i][col] = numbers[i];
        }
    }

    // Set the center space as free
    card[2][2] = 0;
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  ");
            } else {
                printf("%02d  ", card[i][j]);
            }
        }
        printf("\n");
    }
}

int checkWin(int card[BINGO_SIZE][BINGO_SIZE], int marked[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (marked[i][0] && marked[i][1] && marked[i][2] && marked[i][3] && marked[i][4])
            return 1; // win in row

        if (marked[0][i] && marked[1][i] && marked[2][i] && marked[3][i] && marked[4][i])
            return 1; // win in column
    }

    // Check diagonals
    if (marked[0][0] && marked[1][1] && marked[2][2] && marked[3][3] && marked[4][4])
        return 1; // win in left diagonal

    if (marked[0][4] && marked[1][3] && marked[2][2] && marked[3][1] && marked[4][0])
        return 1; // win in right diagonal

    return 0; // no win
}

int main() {
    srand(time(NULL));
    int card[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE] = {0};
    int drawnNumbers[MAX_NUM] = {0};
    int numDrawn = 0;
    int userInput;

    generateBingoCard(card);
    printBingoCard(card);

    printf("\nWelcome to Bingo! Type 1 to start drawing numbers or any other key to exit: ");
    scanf("%d", &userInput);
    if (userInput != 1) {
        printf("Goodbye!\n");
        return 0;
    }

    while (numDrawn < MAX_NUM) {
        int number = rand() % MAX_NUM + 1;
        if (drawnNumbers[number - 1] == 0) { // Check if number is drawn
            drawnNumbers[number - 1] = 1;
            numDrawn++;

            printf("\nNumber drawn: %02d\n", number);
            for (int i = 0; i < BINGO_SIZE; i++) {
                for (int j = 0; j < BINGO_SIZE; j++) {
                    if (card[i][j] == number) {
                        marked[i][j] = 1; // Mark the number
                    }
                }
            }

            printBingoCard(card); // Print updated card
            if (checkWin(card, marked)) {
                printf("Congratulations! You've won!\n");
                break;
            }
        }
    }

    if (numDrawn == MAX_NUM) {
        printf("No more numbers to draw. Game over!\n");
    }

    return 0;
}