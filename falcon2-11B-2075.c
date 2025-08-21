//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Generate a random bingo board
    int board[5][5] = {
        {1, 2, 3, 4, 5},
        {6, 7, 8, 9, 10},
        {11, 12, 13, 14, 15},
        {16, 17, 18, 19, 20},
        {21, 22, 23, 24, 25}
    };

    // Print the bingo board
    printf("Bingo Board:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Generate a random bingo number
    srand(time(NULL));
    int number = rand() % 75;

    // Check if the number is on the board
    int found = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == number) {
                printf("Found number %d at position (%d, %d)\n", number, i, j);
                found = 1;
                break;
            }
        }
    }

    // If the number is not on the board, generate a new one
    if (!found) {
        number = rand() % 75;
    }

    // Check if the new number is on the board
    found = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == number) {
                printf("Found number %d at position (%d, %d)\n", number, i, j);
                found = 1;
                break;
            }
        }
    }

    // If the number is not on the board, generate a new one
    if (!found) {
        number = rand() % 75;
    }

    // Print the number and check if it is a bingo
    printf("Random number: %d\n", number);
    if (number == 0) {
        printf("Bingo!\n");
    }

    return 0;
}