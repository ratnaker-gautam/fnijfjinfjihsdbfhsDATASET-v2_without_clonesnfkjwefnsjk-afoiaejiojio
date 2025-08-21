//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5

void generateCard(int card[SIZE][SIZE]) {
    int numbers[75];
    for (int i = 0; i < 75; i++) {
        numbers[i] = i + 1;
    }

    for (int i = 0; i < 75; i++) {
        int j = rand() % 75;
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            card[i][j] = numbers[i * SIZE + j];
        }
    }

    // Setting the center space as free
    card[SIZE / 2][SIZE / 2] = 0;
}

void printCard(int card[SIZE][SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
}

void markNumber(int card[SIZE][SIZE], int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Marking the number
                return;
            }
        }
    }
}

bool checkWin(int card[SIZE][SIZE]) {
    // Checking rows and columns for win
    for (int i = 0; i < SIZE; i++) {
        if ((card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0) ||
            (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0)) {
            return true;
        }
    }

    // Checking diagonals for win
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) ||
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0)) {
        return true;
    }
    return false;
}

int main() {
    srand(time(NULL));
    
    int playerCard[SIZE][SIZE];
    generateCard(playerCard);
    printf("Your Bingo Card:\n");
    printCard(playerCard);
    
    char playAgain = 'y';
    while (playAgain == 'y' || playAgain == 'Y') {
        int drawnNumber;
        
        printf("\nPress Enter to draw a number...\n");
        getchar();  // Wait for user input
        
        // Simulate drawing a unique number
        drawnNumber = rand() % 75 + 1;
        printf("Drawn number is: %d\n", drawnNumber);
        
        markNumber(playerCard, drawnNumber);
        printf("Updated Bingo Card:\n");
        printCard(playerCard);

        if (checkWin(playerCard)) {
            printf("Bingo! You've won!\n");
            break;
        }

        printf("\nWould you like to draw another number? (y/n): ");
        scanf(" %c", &playAgain);
    }
    
    printf("Thank you for playing! Goodbye!\n");
    return 0;
}