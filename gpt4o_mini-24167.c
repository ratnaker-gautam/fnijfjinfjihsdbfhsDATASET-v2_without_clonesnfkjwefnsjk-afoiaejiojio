//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define NUM_COUNT 75
#define MAX_BALL 75

void initializeCard(int card[SIZE][SIZE]) {
    int num;
    int count[NUM_COUNT] = {0}; // To keep track of numbers already placed

    for(int col = 0; col < SIZE; col++) {
        int start = col * 15 + 1; // Define range for each column
        int end = start + 14;
        for(int row = 0; row < SIZE; row++) {
            do {
                num = (rand() % (end - start + 1)) + start;
            } while (count[num - 1]); // Ensure unique numbers in card
            card[row][col] = num;
            count[num - 1] = 1; // Mark this number as used
        }
    }

    card[SIZE/2][SIZE/2] = 0; // Center space is a free space
}

void printCard(int card[SIZE][SIZE]) {
    printf("\nBingo Card:\n");
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if (card[i][j] == 0)
                printf(" *  ");
            else
                printf("%-3d ", card[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void getRandomBall(int *ball) {
    *ball = (rand() % MAX_BALL) + 1; // Generate a random ball between 1 and 75
}

int checkWin(int card[SIZE][SIZE]) {
    // Check rows and columns for a win
    for(int i = 0; i < SIZE; i++) {
        int rowWin = 1, colWin = 1;
        for(int j = 0; j < SIZE; j++) {
            if (card[i][j] != 0) rowWin = 0; // Row check
            if (card[j][i] != 0) colWin = 0; // Column check
        }
        if (rowWin || colWin) return 1; // Win found
    }

    // Check diagonals
    int diagWin1 = 1, diagWin2 = 1;
    for(int i = 0; i < SIZE; i++) {
        if (card[i][i] != 0) diagWin1 = 0; // Main diagonal
        if (card[i][SIZE - i - 1] != 0) diagWin2 = 0; // Anti-diagonal
    }
    
    return diagWin1 || diagWin2; // Check if diagonal win
}

void markBall(int card[SIZE][SIZE], int ball) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if (card[i][j] == ball) {
                card[i][j] = 0; // Mark as called
                return;
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    int card[SIZE][SIZE];
    int ball;
    int calledBalls[MAX_BALL] = {0}; // To keep track of called balls

    // Initialize Bingo card
    initializeCard(card);
    printCard(card);

    while (1) {
        getRandomBall(&ball);
        if (calledBalls[ball - 1]) continue; // Avoid repeating the same ball
        calledBalls[ball - 1] = 1; // Mark the ball as called

        printf("Drawn Ball: %d\n", ball);
        markBall(card, ball);
        printCard(card);

        // Check for win
        if (checkWin(card)) {
            printf("Bingo! You've won!\n");
            break;
        }
    }

    return 0;
}