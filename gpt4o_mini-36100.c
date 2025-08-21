//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_BALLS 75

// Function prototypes
void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printCard(int card[BINGO_SIZE][BINGO_SIZE]);
void drawBalls(int *drawnBalls, int *numDrawn);
bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]);

// Funny narrating functions
void narrate(const char *message) {
    printf("Announcer: %s\n", message);
}

int main() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE] = {0};
    int drawnBalls[MAX_BALLS] = {0};
    int numDrawn = 0;
    srand(time(NULL));

    narrate("Welcome to the Great C Bingo Extravaganza!");
    narrate("Where numbers fly and dreams take off!");

    // Initialize Bingo Card
    initializeCard(bingoCard);
    printCard(bingoCard);

    while (true) {
        char choice;
        narrate("Would you like to draw a ball? (y/n)");

        // Get user input
        scanf(" %c", &choice);

        if (choice == 'y' || choice == 'Y') {
            drawBalls(drawnBalls, &numDrawn);

            // Check for bingo
            if (checkBingo(bingoCard)) {
                narrate("BINGO! You did it! You're a Bingo Superstar!");
                break;
            } else {
                narrate("No Bingo yet! Try again, you lucky player you!");
            }
        } else if (choice == 'n' || choice == 'N') {
            narrate("Alright, take your time. No pressure! Just hangin' with your Bingo card...");
        } else {
            narrate("Oops! That's not a valid input. Just say 'y' or 'n'.");
        }

        // Show drawn balls
        printf("Drawn Balls: ");
        for (int i = 0; i < numDrawn; i++) {
            printf("%d ", drawnBalls[i]);
        }
        printf("\n\n");
    }

    narrate("Thank you for playing the C Bingo Extravaganza!");

    return 0;
}

// Function to initialize the Bingo card with random numbers
void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int generatedNumbers[MAX_BALLS] = {0};
    int index;

    for (int col = 0; col < BINGO_SIZE; col++) {
        int lowerBound = col * 15 + 1;
        int upperBound = lowerBound + 15;

        for (int row = 0; row < BINGO_SIZE; row++) {
            int num;
            do {
                num = lowerBound + rand() % (upperBound - lowerBound);
            } while (generatedNumbers[num-1] != 0);
            
            generatedNumbers[num-1] = 1;
            card[row][col] = num;
        }
    }

    // Set the center space to free
    card[2][2] = 0;
}

// Function to print the Bingo card
void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("Your Bingo Card:\n");
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0)
                printf(" *  ");
            else
                printf("%2d  ", card[row][col]);
        }
        printf("\n");
    }
}

// Function to draw bingo balls
void drawBalls(int *drawnBalls, int *numDrawn) {
    int newBall;
    do {
        newBall = rand() % MAX_BALLS + 1;
    } while (drawnBalls[newBall-1] != 0);

    drawnBalls[newBall-1] = 1;
    (*numDrawn)++;
    narrate("A new ball has been drawn!");
    printf("Ball drawn: %d\n", newBall);
}

// Function to check for Bingo
bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows for Bingo
    for (int row = 0; row < BINGO_SIZE; row++) {
        bool rowBingo = true;
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] != 0) {
                rowBingo = false;
                break;
            }
        }
        if (rowBingo) {
            return true;
        }
    }

    // Check columns for Bingo
    for (int col = 0; col < BINGO_SIZE; col++) {
        bool colBingo = true;
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (card[row][col] != 0) {
                colBingo = false;
                break;
            }
        }
        if (colBingo) {
            return true;
        }
    }

    // Check diagonals for Bingo
    bool diagBingo1 = true;
    bool diagBingo2 = true;
    
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) {
            diagBingo1 = false;
        }
        if (card[i][BINGO_SIZE - i - 1] != 0) {
            diagBingo2 = false;
        }
    }

    return diagBingo1 || diagBingo2;
}