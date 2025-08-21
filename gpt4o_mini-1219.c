//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5
#define BINGO_NUMBERS 75
#define MAX_CALLS 75

void generateCard(int card[SIZE][SIZE]);
void printCard(int card[SIZE][SIZE]);
void markNumber(int card[SIZE][SIZE], int num);
bool checkBingo(int card[SIZE][SIZE]);
void callNumber(int calledNumbers[], int *index);
void printCalledNumbers(int calledNumbers[], int index);

int main() {
    srand(time(NULL));

    int bingoCard[SIZE][SIZE];
    generateCard(bingoCard);
    
    int calledNumbers[MAX_CALLS];
    int callIndex = 0;
    
    printf("Welcome to the C Bingo Game!\n");
    printf("Here is your Bingo card:\n");
    printCard(bingoCard);
    
    while (true) {
        callNumber(calledNumbers, &callIndex);
        
        // Check if the number called is on the card
        markNumber(bingoCard, calledNumbers[callIndex - 1]);
        printf("You called number: %d\n", calledNumbers[callIndex - 1]);
        printCard(bingoCard);
        
        // Check for a Bingo
        if (checkBingo(bingoCard)) {
            printf("BINGO! You've won!\n");
            break;
        }

        // Print called numbers
        printCalledNumbers(calledNumbers, callIndex);
    }

    return 0;
}

void generateCard(int card[SIZE][SIZE]) {
    int num;
    for (int i = 0; i < SIZE; i++) {
        // Clear the column numbers
        int columnNumbers[SIZE] = {0};
        
        for (int j = 0; j < SIZE; j++) {
            switch (i) {
                case 0: num = rand() % 15 + 1; break;          // B: 1 - 15
                case 1: num = rand() % 15 + 16; break;        // I: 16 - 30
                case 2: num = rand() % 15 + 31; break;        // N: 31 - 45
                case 3: num = rand() % 15 + 46; break;        // G: 46 - 60
                case 4: num = rand() % 15 + 61; break;        // O: 61 - 75
            }
            
            // Ensure no duplicate numbers in the same column
            while (true) {
                bool found = false;
                for (int k = 0; k < j; k++) {
                    if (columnNumbers[k] == num) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    columnNumbers[j] = num;
                    card[j][i] = num;
                    break;
                }
                num = rand() % (15 + (15 * i)) + (1 + (15 * i)); // Adjust for ranges
            }
        }
    }
    card[2][2] = 0; // Free space in the center
}

void printCard(int card[SIZE][SIZE]) {
    printf("---------------------\n");
    printf("|  B |  I |  N |  G |  O |\n");
    printf("---------------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("|");
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == 0)
                printf(" * |");
            else
                printf(" %2d|", card[i][j]);
        }
        printf("\n---------------------\n");
    }
}

void markNumber(int card[SIZE][SIZE], int num) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == num) {
                card[i][j] = 0; // Mark as called
                return;
            }
        }
    }
}

bool checkBingo(int card[SIZE][SIZE]) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        bool rowBingo = true;
        bool colBingo = true;

        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] != 0) rowBingo = false;
            if (card[j][i] != 0) colBingo = false;
        }

        if (rowBingo || colBingo) return true;
    }
    
    // Check diagonals
    bool diag1Bingo = true, diag2Bingo = true;
    for (int i = 0; i < SIZE; i++) {
        if (card[i][i] != 0) diag1Bingo = false;
        if (card[i][SIZE - 1 - i] != 0) diag2Bingo = false;
    }
    
    return diag1Bingo || diag2Bingo;
}

void callNumber(int calledNumbers[], int *index) {
    int num;
    while (true) {
        num = rand() % BINGO_NUMBERS + 1;
        bool alreadyCalled = false;
        
        // Check if number has already been called
        for (int i = 0; i < *index; i++) {
            if (calledNumbers[i] == num) {
                alreadyCalled = true;
                break;
            }
        }
        
        if (!alreadyCalled) {
            calledNumbers[*index] = num;
            (*index)++;
            break;
        }
    }
}

void printCalledNumbers(int calledNumbers[], int index) {
    printf("Numbers called so far: ");
    for (int i = 0; i < index; i++) {
        printf("%d ", calledNumbers[i]);
    }
    printf("\n");
}