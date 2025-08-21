//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MAX_NUMBER 75

// Function to initialize the bingo card
void initializeCard(int card[SIZE][SIZE]) {
    int numbers[MAX_NUMBER] = {0};
    int count = 0;
    
    while (count < SIZE * SIZE) {
        int num = rand() % MAX_NUMBER + 1;
        if (numbers[num - 1] == 0) {
            numbers[num - 1] = 1;
            card[count / SIZE][count % SIZE] = num;
            count++;
        }
    }
}

// Function to print the bingo card
void printCard(int card[SIZE][SIZE]) {
    printf("Bingo Card:\n");
    printf("  B   I   N   G   O\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%3d ", card[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if a number is in the card
int checkNumber(int card[SIZE][SIZE], int num) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == num) {
                card[i][j] = -1; // Mark the number
                return 1; // Number found
            }
        }
    }
    return 0; // Number not found
}

// Function to check if there is a bingo
int checkBingo(int card[SIZE][SIZE]) {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        int bingo = 1;
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] != -1) {
                bingo = 0; // Not a bingo
                break;
            }
        }
        if (bingo) {
            return 1; // Bingo in a row
        }
    }

    // Check columns
    for (int j = 0; j < SIZE; j++) {
        int bingo = 1;
        for (int i = 0; i < SIZE; i++) {
            if (card[i][j] != -1) {
                bingo = 0; // Not a bingo
                break;
            }
        }
        if (bingo) {
            return 1; // Bingo in a column
        }
    }

    // Check diagonals
    int bingo1 = 1, bingo2 = 1;
    for (int i = 0; i < SIZE; i++) {
        if (card[i][i] != -1) {
            bingo1 = 0; // Not a bingo
        }
        if (card[i][SIZE - i - 1] != -1) {
            bingo2 = 0; // Not a bingo
        }
    }
    if (bingo1 || bingo2) {
        return 1; // Bingo in a diagonal
    }

    return 0; // No bingo
}

// Function to generate and call numbers
void playBingo(int card[SIZE][SIZE]) {
    int calledNumbers[MAX_NUMBER] = {0};
    int numCalled = 0;

    while (1) {
        int num = rand() % MAX_NUMBER + 1;
        if (calledNumbers[num - 1] == 0) {
            calledNumbers[num - 1] = 1;
            numCalled++;
            printf("Number called: %d\n", num);
            if (checkNumber(card, num)) {
                printf("Number %d found on the card!\n", num);
            } else {
                printf("Number %d not found on the card.\n", num);
            }
            if (checkBingo(card)) {
                printf("Bingo! You have won the game after calling %d numbers!\n", numCalled);
                break;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int card[SIZE][SIZE];

    initializeCard(card);
    printCard(card);
    playBingo(card);

    return 0;
}