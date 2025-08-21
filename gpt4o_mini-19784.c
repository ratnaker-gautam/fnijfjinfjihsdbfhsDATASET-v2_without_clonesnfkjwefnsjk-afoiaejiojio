//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

typedef struct {
    int card[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeBingoCard(BingoCard *card);
void printBingoCard(BingoCard *card);
void markNumber(BingoCard *card, int number);
int checkForWin(BingoCard *card);
void callNumbers(int *calledNumbers, int *index);
void displayCalledNumbers(int *calledNumbers, int count);

int main() {
    srand(time(NULL));
    BingoCard playerCard;
    int calledNumbers[MAX_NUMBER] = {0};
    int index = 0;
    int choice;

    initializeBingoCard(&playerCard);

    printf("Welcome to the Bingo Game!\n");
    printf("Your Bingo Card:\n");
    printBingoCard(&playerCard);

    do {
        callNumbers(calledNumbers, &index);
        printf("Do you want to continue (1 for Yes, 0 for No)? ");
        scanf("%d", &choice);

        if (choice == 1) {
            // Simulate calling a number
            int calledNumber = (rand() % MAX_NUMBER) + 1;
            printf("Called number: %d\n", calledNumber);
            markNumber(&playerCard, calledNumber);
            displayCalledNumbers(calledNumbers, index);
            if (checkForWin(&playerCard)) {
                printf("Congratulations! You have BINGO!\n");
                break;
            }
        }
    } while (choice != 0);

    printf("Thank you for playing Bingo!\n");
    return 0;
}

void initializeBingoCard(BingoCard *card) {
    int numbers = 0;
    int temp;
    int valid;

    // Initialize marked array
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card->marked[i][j] = 0;
        }
    }

    // Generate unique numbers for the Bingo card
    for (int col = 0; col < BINGO_SIZE; col++) {
        int start = col * 15 + 1;
        int end = start + 14;
        temp = start - 1;

        for (int row = 0; row < BINGO_SIZE; row++) {
            do {
                valid = 1;
                temp = (rand() % (end - start + 1)) + start;
                for (int k = 0; k < row; k++) {
                    if (card->card[k][col] == temp) {
                        valid = 0;
                        break;
                    }
                }
            } while (!valid);

            card->card[row][col] = temp;
        }
    }

    // Set the center space to free (N column)
    card->card[2][2] = 0; // Free space
}

void printBingoCard(BingoCard *card) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->card[i][j] == 0)
                printf(" *  "); // Free Space
            else
                printf("%2d  ", card->card[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->card[i][j] == number) {
                card->marked[i][j] = 1; // Mark the number
            }
        }
    }
}

int checkForWin(BingoCard *card) {
    // Check rows and columns for a win
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card->marked[i][0] && card->marked[i][1] && 
            card->marked[i][2] && card->marked[i][3] && 
            card->marked[i][4]) ||
            (card->marked[0][i] && card->marked[1][i] && 
            card->marked[2][i] && card->marked[3][i] && 
            card->marked[4][i])) {
            return 1; // Win
        }
    }
    
    // Check diagonals
    if ((card->marked[0][0] && card->marked[1][1] &&
         card->marked[2][2] && card->marked[3][3] &&
         card->marked[4][4]) ||
        (card->marked[0][4] && card->marked[1][3] &&
         card->marked[2][2] && card->marked[3][1] &&
         card->marked[4][0])) {
        return 1; // Win
    }
    
    return 0; // No win
}

void callNumbers(int *calledNumbers, int *index) {
    // Simulate calling random numbers
    int number;
    do {
        number = (rand() % MAX_NUMBER) + 1;
    } while (calledNumbers[number - 1]);

    calledNumbers[number - 1] = 1;
    (*index)++;
}

void displayCalledNumbers(int *calledNumbers, int count) {
    printf("Called Numbers: ");
    for (int i = 0; i < MAX_NUMBER; i++) {
        if (calledNumbers[i]) {
            printf("%d ", i + 1);
        }
    }
    printf("\n");
}