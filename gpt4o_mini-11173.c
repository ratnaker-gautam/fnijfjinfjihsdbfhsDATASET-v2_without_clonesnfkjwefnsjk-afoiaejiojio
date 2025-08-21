//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MAX_NUM 75

// Function declarations
void initializeCard(int card[SIZE][SIZE]);
void printCard(int card[SIZE][SIZE]);
int checkWin(int card[SIZE][SIZE], int numbersCalled[MAX_NUM]);
void callNumber(int numbersCalled[MAX_NUM], int *index);
void resetNumbersCalled(int numbersCalled[MAX_NUM]);

int main() {
    srand(time(NULL)); // Seed for random number generation

    int bingoCard[SIZE][SIZE];
    int numbersCalled[MAX_NUM] = {0};
    int calledIndex = 0;
    int gameRunning = 1;

    printf("Welcome to the Bingo Game!\n");
    initializeCard(bingoCard);
    printCard(bingoCard);
    
    while (gameRunning) {
        char choice;
        printf("\nPress 'C' to call a number or 'Q' to quit: ");
        scanf(" %c", &choice);

        if (choice == 'C' || choice == 'c') {
            callNumber(numbersCalled, &calledIndex);
            printf("Numbers called so far:\n");
            for (int i = 0; i < calledIndex; i++) {
                printf("%d ", numbersCalled[i]);
            }
            printf("\n");

            if (checkWin(bingoCard, numbersCalled)) {
                printf("Bingo! You've won!\n");
                gameRunning = 0;
            }
        } else if (choice == 'Q' || choice == 'q') {
            printf("Thanks for playing!\n");
            gameRunning = 0;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

// Function definitions
void initializeCard(int card[SIZE][SIZE]) {
    int num, row, col;
    int numsUsed[MAX_NUM] = {0};

    // Generate unique bingo numbers
    for (col = 0; col < SIZE; col++) {
        for (row = 0; row < SIZE; row++) {
            do {
                num = (rand() % (15)) + (col * 15) + 1;
            } while (numsUsed[num]); // Ensure the number hasn't been used
            card[row][col] = num;
            numsUsed[num] = 1; // Mark number as used
        }
    }

    card[2][2] = 0; // Free space in the center
}

void printCard(int card[SIZE][SIZE]) {
    printf("Your Bingo Card:\n");
    printf(" B   I   N   G   O\n");

    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%-3d ", card[row][col]);
            }
        }
        printf("\n");
    }
}

int checkWin(int card[SIZE][SIZE], int numbersCalled[MAX_NUM]) {
    int i, j;

    // Check rows for winning combination
    for (i = 0; i < SIZE; i++) {
        int win = 1;
        for (j = 0; j < SIZE; j++) {
            if (card[i][j] != 0 && !numbersCalled[card[i][j]]) {
                win = 0;
                break;
            }
        }
        if (win) return 1; // Win found
    }

    // Check columns for winning combination
    for (i = 0; i < SIZE; i++) {
        int win = 1;
        for (j = 0; j < SIZE; j++) {
            if (card[j][i] != 0 && !numbersCalled[card[j][i]]) {
                win = 0;
                break;
            }
        }
        if (win) return 1; // Win found
    }

    // Check diagonal (top-left to bottom-right)
    int win = 1;
    for (i = 0; i < SIZE; i++) {
        if (card[i][i] != 0 && !numbersCalled[card[i][i]]) {
            win = 0;
            break;
        }
    }
    if (win) return 1; // Win found

    // Check diagonal (top-right to bottom-left)
    win = 1;
    for (i = 0; i < SIZE; i++) {
        if (card[i][SIZE - i - 1] != 0 && !numbersCalled[card[i][SIZE - i - 1]]) {
            win = 0;
            break;
        }
    }
    return win;
}

void callNumber(int numbersCalled[MAX_NUM], int *index) {
    int number;
    do {
        number = rand() % MAX_NUM + 1;
    } while (numbersCalled[number]);
    
    numbersCalled[number] = 1; // Mark the number as called
    (*index)++;
    printf("The number called is: %d\n", number);
}

void resetNumbersCalled(int numbersCalled[MAX_NUM]) {
    for (int i = 0; i < MAX_NUM; i++) {
        numbersCalled[i] = 0; // Reset all called numbers
    }
}