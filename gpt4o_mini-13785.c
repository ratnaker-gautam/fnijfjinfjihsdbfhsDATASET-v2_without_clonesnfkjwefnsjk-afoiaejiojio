//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MAX_NUMBER 75

// Function prototypes
void generateCard(int card[SIZE][SIZE]);
void printCard(const int card[SIZE][SIZE]);
void markNumber(int card[SIZE][SIZE], int number);
int checkWin(const int card[SIZE][SIZE]);

int main() {
    int bingoCard[SIZE][SIZE] = {0};
    int calledNumber;
    int won = 0;

    srand(time(NULL));

    generateCard(bingoCard);
    
    printf("Welcome to Bingo! Your card is:\n");
    printCard(bingoCard);

    while (!won) {
        printf("Enter a called number (1-75) or -1 to quit: ");
        scanf("%d", &calledNumber);

        if (calledNumber == -1) {
            printf("Thanks for playing!\n");
            break;
        }

        if (calledNumber < 1 || calledNumber > MAX_NUMBER) {
            printf("Invalid number. Please enter a number between 1 and 75.\n");
            continue;
        }

        markNumber(bingoCard, calledNumber);
        printf("Updated card:\n");
        printCard(bingoCard);
        
        won = checkWin(bingoCard);
        
        if (won) {
            printf("Congratulations! You have won Bingo!\n");
        }
    }

    return 0;
}

// Function to generate a bingo card.
void generateCard(int card[SIZE][SIZE]) {
    int number;
    int uniqueNumbers[MAX_NUMBER] = {0};
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            do {
                number = rand() % MAX_NUMBER + 1;
            } while (uniqueNumbers[number - 1]);

            uniqueNumbers[number - 1] = 1;
            card[i][j] = number;
        }
    }

    // Set the center space to 0 (free space)
    card[SIZE / 2][SIZE / 2] = 0;
}

// Function to print the bingo card.
void printCard(const int card[SIZE][SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  ");
            } else {
                printf("%-3d ", card[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Function to mark a number on the bingo card.
void markNumber(int card[SIZE][SIZE], int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0;  // Mark as called
            }
        }
    }
}

// Function to check if the bingo card has a winning condition.
int checkWin(const int card[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        int winRow = 1, winCol = 1;

        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] != 0) {
                winRow = 0;
            }
            if (card[j][i] != 0) {
                winCol = 0;
            }
        }

        if (winRow || winCol) {
            return 1;  // Win found in either row or column
        }
    }

    // Check diagonals
    int winDiagonal1 = 1, winDiagonal2 = 1;
    for (int i = 0; i < SIZE; i++) {
        if (card[i][i] != 0) {
            winDiagonal1 = 0;
        }
        if (card[i][SIZE - i - 1] != 0) {
            winDiagonal2 = 0;
        }
    }

    return winDiagonal1 || winDiagonal2;
}