//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the possible bingo numbers
#define BINGO_NUMBERS 100
int bingoNumbers[BINGO_NUMBERS] = { 0 };

int main() {
    // Initialize the bingo numbers
    srand(time(0));
    for (int i = 1; i <= BINGO_NUMBERS; i++) {
        bingoNumbers[i - 1] = rand() % 75 + 1; // 1-75
    }

    // Print the bingo numbers
    printf("Bingo numbers:\n");
    for (int i = 0; i < BINGO_NUMBERS; i++) {
        printf("%d ", bingoNumbers[i]);
    }
    printf("\n");

    // Get user input for the bingo card
    printf("Enter the number of rows and columns for the bingo card:\n");
    int rows, cols;
    scanf("%d %d", &rows, &cols);

    // Generate the bingo card
    int card[rows][cols];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            card[i][j] = bingoNumbers[rand() % BINGO_NUMBERS];
        }
    }

    // Print the bingo card
    printf("Bingo card:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }

    // Check for a bingo
    int marked[BINGO_NUMBERS];
    for (int i = 0; i < BINGO_NUMBERS; i++) {
        marked[i] = 0;
    }

    int x = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (card[i][j] == bingoNumbers[x]) {
                marked[x] = 1;
                x++;
            }
        }
    }

    for (int i = 0; i < BINGO_NUMBERS; i++) {
        if (marked[i] == 1) {
            printf("Bingo!\n");
            break;
        }
    }

    return 0;
}