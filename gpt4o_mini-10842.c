//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Function to print the Bingo card
void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    printf("---------------------\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[j][i] == 0)
                printf(" *  ");
            else
                printf("%2d  ", card[j][i]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to generate a Bingo card
void generateCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int columnRanges[BINGO_SIZE][2] = {
        {1, 15}, {16, 30}, {31, 45}, {46, 60}, {61, 75}
    };

    for (int col = 0; col < BINGO_SIZE; col++) {
        int nums[15] = {0};
        for (int count = 0; count < 5; count++) {
            int number;
            bool unique;
            do {
                unique = true;
                number = rand() % (columnRanges[col][1] - columnRanges[col][0] + 1) + columnRanges[col][0];
                for (int i = 0; i < count; i++) {
                    if (nums[i] == number) {
                        unique = false;
                        break;
                    }
                }
            } while (!unique);
            nums[count] = number;
        }
        for (int count = 0; count < 5; count++) {
            card[count][col] = nums[count];
        }
    }
    card[2][2] = 0; // Free space in the middle
}

// Function to call a number randomly
int callNumber(bool calledNumbers[MAX_NUMBER + 1]) {
    int number;
    while (1) {
        number = rand() % MAX_NUMBER + 1;
        if (!calledNumbers[number]) {
            calledNumbers[number] = true;
            return number;
        }
    }
}

// Function to check for Bingo
bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0) ||
            (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0)) {
            return true;
        }
    }
    // Check diagonals
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) || 
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0)) {
        return true;
    }
    return false;
}

// Main function to run the Bingo Simulator
int main() {
    srand(time(NULL));

    int playerCard[BINGO_SIZE][BINGO_SIZE] = {0};
    bool calledNumbers[MAX_NUMBER + 1] = {false};
    char playAgain;

    do {
        printf("Welcome to Bingo Simulator!\n");
        generateCard(playerCard);
        printCard(playerCard);

        int calledCount = 0;
        printf("Let's start calling numbers!\n");

        while (true) {
            int numberCalled = callNumber(calledNumbers);
            calledCount++;
            printf("Number called: %d\n", numberCalled);
            if (numberCalled == 0) continue; // Ignore free space
            
            // Mark the card if the number is called
            for (int i = 0; i < BINGO_SIZE; i++) {
                for (int j = 0; j < BINGO_SIZE; j++) {
                    if (playerCard[j][i] == numberCalled) {
                        playerCard[j][i] = 0; // Mark number
                    }
                }
            }

            printCard(playerCard);

            if (checkBingo(playerCard)) {
                printf("Bingo! You've won after calling %d numbers!\n", calledCount);
                break;
            }
        }

        printf("Would you like to play again? (y/n): ");
        scanf(" %c", &playAgain);
    } while (playAgain == 'y' || playAgain == 'Y');

    printf("Thank you for playing Bingo Simulator! Goodbye!\n");
    return 0;
}