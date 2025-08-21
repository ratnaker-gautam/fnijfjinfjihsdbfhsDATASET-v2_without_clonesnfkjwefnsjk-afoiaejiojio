//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define NUMBERS_RANGE 75

// Function to generate a bingo card
void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int colStart[] = {1, 16, 31, 46, 61}; 
    for (int col = 0; col < BINGO_SIZE; col++) {
        int nums[BINGO_SIZE];
        for (int i = 0; i < BINGO_SIZE; i++) {
            nums[i] = colStart[col] + i;
        }

        for (int i = BINGO_SIZE - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            int temp = nums[i];
            nums[i] = nums[j];
            nums[j] = temp;
        }

        for (int row = 0; row < BINGO_SIZE; row++) {
            card[row][col] = nums[row];
        }
    }

    card[2][2] = 0; // Free space
}

// Function to display the bingo card
void displayBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%-3d ", card[row][col]);
            }
        }
        printf("\n");
    }
}

// Function to check if the card has Bingo
bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows
    for (int row = 0; row < BINGO_SIZE; row++) {
        bool rowBingo = true;
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] != 0) {
                rowBingo = false;
                break;
            }
        }
        if (rowBingo) return true;
    }

    // Check columns
    for (int col = 0; col < BINGO_SIZE; col++) {
        bool colBingo = true;
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (card[row][col] != 0) {
                colBingo = false;
                break;
            }
        }
        if (colBingo) return true;
    }

    // Check diagonal (top-left to bottom-right)
    bool diagBingo1 = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) {
            diagBingo1 = false;
            break;
        }
    }
    if (diagBingo1) return true;

    // Check diagonal (top-right to bottom-left)
    bool diagBingo2 = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][BINGO_SIZE - 1 - i] != 0) {
            diagBingo2 = false;
            break;
        }
    }

    return diagBingo2;
}

// Function to call a random number
int callRandomNumber(bool calledNumbers[NUMBERS_RANGE]) {
    int number;
    do {
        number = rand() % NUMBERS_RANGE + 1;
    } while (calledNumbers[number]);
    calledNumbers[number] = true;
    return number;
}

int main() {
    srand(time(NULL));

    int card[BINGO_SIZE][BINGO_SIZE];
    bool calledNumbers[NUMBERS_RANGE + 1] = {false};
    bool gameWon = false;

    generateBingoCard(card);
    displayBingoCard(card);

    printf("Bingo Game Started! Press Enter to draw numbers...");
    getchar();

    while (!gameWon) {
        int calledNumber = callRandomNumber(calledNumbers);
        printf("Called Number: %d\n", calledNumber);

        // Check if the called number is present and mark it
        for (int row = 0; row < BINGO_SIZE; row++) {
            for (int col = 0; col < BINGO_SIZE; col++) {
                if (card[row][col] == calledNumber) {
                    card[row][col] = 0;  // Mark the number
                }
            }
        }

        displayBingoCard(card);
        gameWon = checkBingo(card);

        if (gameWon) {
            printf("Bingo! You've won the game!\n");
            break;
        }

        printf("Press Enter to draw a new number...");
        getchar();
    }

    return 0;
}