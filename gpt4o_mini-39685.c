//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define BINGO_SIZE 5
#define MAX_NUM 75
#define NAME_LENGTH 30

// Bingo card structure
typedef struct {
    int card[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
    char playerName[NAME_LENGTH];
} BingoCard;

// Function to initialize the bingo card
void initializeCard(BingoCard *bingo) {
    srand(time(NULL));
    int numbers[MAX_NUM] = {0};
    
    // Fill the card with unique random numbers
    for (int col = 0; col < BINGO_SIZE; col++) {
        int start = col * 15 + 1;
        int end = start + 14;
        for (int row = 0; row < BINGO_SIZE; row++) {
            int num;
            do {
                num = rand() % (end - start + 1) + start;
            } while (numbers[num - 1] != 0); // Check for uniqueness
            numbers[num - 1] = 1;
            bingo->card[row][col] = num;
            bingo->marked[row][col] = false; // Mark all as unmarked
        }
    }
    bingo->marked[2][2] = true; // Free space in the center
}

// Function to print the Bingo card
void printCard(BingoCard bingo) {
    printf("Bingo Card for %s:\n", bingo.playerName);
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (bingo.marked[row][col]) {
                printf(" *  "); // Mark the number
            } else {
                printf("%2d  ", bingo.card[row][col]);
            }
        }
        printf("\n");
    }
}

// Function to mark a number on the Bingo card
bool markNumber(BingoCard *bingo, int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (bingo->card[row][col] == number) {
                bingo->marked[row][col] = true;
                return true;
            }
        }
    }
    return false;
}

// Function to check for Bingo (win)
bool checkBingo(BingoCard bingo) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((bingo.marked[i][0] && bingo.marked[i][1] && bingo.marked[i][2] 
            && bingo.marked[i][3] && bingo.marked[i][4]) ||
            (bingo.marked[0][i] && bingo.marked[1][i] && bingo.marked[2][i] 
            && bingo.marked[3][i] && bingo.marked[4][i])) {
            return true;
        }
    }
    // Check diagonals
    if ((bingo.marked[0][0] && bingo.marked[1][1] && bingo.marked[2][2] 
        && bingo.marked[3][3] && bingo.marked[4][4]) ||
        (bingo.marked[0][4] && bingo.marked[1][3] && bingo.marked[2][2] 
        && bingo.marked[3][1] && bingo.marked[4][0])) {
        return true;
    }
    return false;
}

// Function to simulate the game
void playBingo() {
    BingoCard player;
    int numCalled;
    int numbersCalled[MAX_NUM] = {0};
    printf("Enter your name: ");
    fgets(player.playerName, NAME_LENGTH, stdin);
    player.playerName[strcspn(player.playerName, "\n")] = 0; // Remove newline

    initializeCard(&player);
    
    printf("Press Enter to start calling numbers...\n");
    getchar();
    
    while (1) {
        numCalled = rand() % MAX_NUM + 1;
        if (numbersCalled[numCalled - 1] != 0) continue; // Number already called
        numbersCalled[numCalled - 1] = 1; 

        printf("Number called: %d\n", numCalled);
        if (markNumber(&player, numCalled)) {
            printf("Number %d marked on the card!\n", numCalled);
        } else {
            printf("Number %d is not on the card.\n", numCalled);
        }
        printCard(player);

        if (checkBingo(player)) {
            printf("Bingo! %s wins!\n", player.playerName);
            break;
        }
        
        printf("Press Enter to continue calling...\n");
        getchar();
    }
}

// Main function
int main() {
    playBingo();
    return 0;
}