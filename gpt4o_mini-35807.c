//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5
#define MAX_NUM 75

void initializeCard(int card[SIZE][SIZE]);
void printCard(int card[SIZE][SIZE], bool marked[SIZE][SIZE]);
void markNumber(int card[SIZE][SIZE], bool marked[SIZE][SIZE], int number);
bool checkWin(bool marked[SIZE][SIZE]);
void drawNumber(int *number);

int main() {
    int bingoCard[SIZE][SIZE];
    bool marked[SIZE][SIZE] = {false}; 
    srand(time(NULL)); 

    // Initialize Bingo Card
    initializeCard(bingoCard);
    printf("*** Welcome to the Bingo Simulator! ***\n");
    printf("Here's your Bingo Card:\n");
    printCard(bingoCard, marked);

    // Main game loop
    while (true) {
        int number;
        drawNumber(&number);
        printf("Number drawn: %d\n", number);
        
        markNumber(bingoCard, marked, number);
        printCard(bingoCard, marked);

        if (checkWin(marked)) {
            printf("Bingo! You've won!\n");
            break;
        }

        char choice;
        printf("Continue playing? (y/n): ");
        scanf(" %c", &choice);
        if (choice != 'y') {
            printf("Thank you for playing! Goodbye!\n");
            break;
        }
    }

    return 0;
}

void initializeCard(int card[SIZE][SIZE]) {
    int columnNumbers[SIZE][MAX_NUM] = {0}; 
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < MAX_NUM; j++) {
            columnNumbers[i][j] = 0;
        }
    }

    for (int col = 0; col < SIZE; col++) {
        int start = col * 15 + 1;
        int end = start + 14;
        int numsNeeded = SIZE;

        while (numsNeeded > 0) {
            int num = rand() % (end - start + 1) + start;
            bool found = false;

            for (int prev = 0; prev < SIZE; prev++) {
                if (card[prev][col] == num) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                card[SIZE - numsNeeded][col] = num;
                numsNeeded--;
            }
        }
    }

    card[SIZE / 2][SIZE / 2] = 0;  // Free space
}

void printCard(int card[SIZE][SIZE], bool marked[SIZE][SIZE]) {
    printf("-----------------------------------\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (marked[i][j]) {
                printf("[ X ] ");
            } else {
                if (card[i][j] == 0) {
                    printf("[ * ] ");  // Free space
                } else {
                    printf("[ %2d ] ", card[i][j]);
                }
            }
        }
        printf("\n");
    }
    printf("-----------------------------------\n");
}

void markNumber(int card[SIZE][SIZE], bool marked[SIZE][SIZE], int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == number) {
                marked[i][j] = true; 
                printf("Marked: %d\n", number);
            }
        }
    }
}

bool checkWin(bool marked[SIZE][SIZE]) {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        bool win = true;
        for (int j = 0; j < SIZE; j++) {
            if (!marked[i][j]) {
                win = false;
                break;
            }
        }
        if (win) return true; 
    }

    // Check columns
    for (int i = 0; i < SIZE; i++) {
        bool win = true;
        for (int j = 0; j < SIZE; j++) {
            if (!marked[j][i]) {
                win = false;
                break;
            }
        }
        if (win) return true; 
    }

    // Check diagonals
    bool win = true;
    for (int i = 0; i < SIZE; i++) {
        if (!marked[i][i]) {
            win = false;
            break;
        }
    }
    if (win) return true;
    
    win = true;
    for (int i = 0; i < SIZE; i++) {
        if (!marked[i][SIZE - i - 1]) {
            win = false;
            break;
        }
    }
    return win; 
}

void drawNumber(int *number) {
    *number = rand() % MAX_NUM + 1; 
}