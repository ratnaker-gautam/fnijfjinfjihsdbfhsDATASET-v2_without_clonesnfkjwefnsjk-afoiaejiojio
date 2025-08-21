//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Structure to represent a Bingo card
typedef struct {
    int card[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

// Function prototypes
void generateCard(BingoCard *bingoCard);
void printCard(BingoCard *bingoCard);
void markNumber(BingoCard *bingoCard, int number);
int checkBingo(BingoCard *bingoCard);
void playBingo(BingoCard *bingoCard);

int main() {
    srand(time(NULL));
    BingoCard myCard;

    printf("Welcome to the Wacky Bingo Game!\n");
    printf("Prepare your silly faces and your luck, because here we go!\n");
     
    generateCard(&myCard);
    printCard(&myCard);
    playBingo(&myCard);

    return 0;
}

// Function to generate a Bingo card
void generateCard(BingoCard *bingoCard) {
    // Generate columns: B, I, N, G, O
    for (int i = 0; i < BINGO_SIZE; i++) {
        int min = 1 + i * 15; // Min number for each column
        int max = min + 15; // Max number for each column
        int count = 0;

        while (count < BINGO_SIZE) {
            int num = (rand() % (max - min)) + min;
            // Check for duplicates
            int exists = 0;
            for (int j = 0; j < count; j++) {
                if (bingoCard->card[j][i] == num) {
                    exists = 1; // Found a duplicate
                    break;
                }
            }
            if (!exists) {
                bingoCard->card[count][i] = num;
                count++;
            }
        }
    }
    bingoCard->card[2][2] = 0; // Free space
}

// Function to print the Bingo card
void printCard(BingoCard *bingoCard) {
    printf("Here's your Bingo Card:\n");
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingoCard->card[i][j] == 0) {
                printf(" *  "); // Free space marked with '*'
            } else {
                printf("%-3d ", bingoCard->card[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to mark a number on the Bingo card
void markNumber(BingoCard *bingoCard, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingoCard->card[i][j] == number) {
                bingoCard->marked[i][j] = 1; // Mark it
                printf("Marking number %d! What a coincidence! You must be lucky!\n", number);
            }
        }
    }
}

// Function to check for Bingo
int checkBingo(BingoCard *bingoCard) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((bingoCard->marked[i][0] && bingoCard->marked[i][1] &&
             bingoCard->marked[i][2] && bingoCard->marked[i][3] &&
             bingoCard->marked[i][4]) || // Check rows
            (bingoCard->marked[0][i] && bingoCard->marked[1][i] &&
             bingoCard->marked[2][i] && bingoCard->marked[3][i] &&
             bingoCard->marked[4][i])) { // Check columns
            return 1; // Bingo!
        }
    }

    // Check diagonals
    if ((bingoCard->marked[0][0] && bingoCard->marked[1][1] &&
         bingoCard->marked[2][2] && bingoCard->marked[3][3] &&
         bingoCard->marked[4][4]) || // Left diagonal
        (bingoCard->marked[0][4] && bingoCard->marked[1][3] &&
         bingoCard->marked[2][2] && bingoCard->marked[3][1] &&
         bingoCard->marked[4][0])) { // Right diagonal
        return 1; // Bingo!
    }

    return 0; // No Bingo yet
}

// Function to simulate playing Bingo
void playBingo(BingoCard *bingoCard) {
    int numberCalled;
    int bingo = 0;

    while (!bingo) {
        numberCalled = (rand() % MAX_NUMBER) + 1; // Call a random number
        printf("Oh wow! The number called is %d! Grab your lucky charms!\n", numberCalled);
        
        markNumber(bingoCard, numberCalled);
        printCard(bingoCard);

        bingo = checkBingo(bingoCard);
        if (bingo) {
            printf("Hooray! You've just yelled BINGO! Celebrate with a silly dance!\n");
        }
        printf("Press Enter to continue, or shout BINGO if you have it!\n");
        getchar(); // Wait for user to press Enter
    }
}