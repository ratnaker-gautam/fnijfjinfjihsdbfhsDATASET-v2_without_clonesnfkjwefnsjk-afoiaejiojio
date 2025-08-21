//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the bingo board
    int board[5][5];
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            board[i][j] = 0;
        }
    }

    // Fill the bingo board with random numbers
    for (int i = 0; i < 25; i++) {
        int number = (rand() % 75) + 1;
        int found = 0;
        while (!found) {
            for (int j = 0; j < 5; j++) {
                for (int k = 0; k < 5; k++) {
                    if (board[j][k] == number) {
                        found = 1;
                        break;
                    }
                }
            }
            if (!found) {
                board[rand() % 5][rand() % 5] = number;
            }
        }
    }

    // Print the bingo board
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Get the player's input
    int input = 0;
    while (input != -1) {
        printf("Enter a number (-1 to quit): ");
        scanf("%d", &input);

        // Check if the number is on the bingo board
        int found = 0;
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (board[i][j] == input) {
                    board[i][j] = -1;
                    found = 1;
                    break;
                }
            }
        }

        // Check if the player has won
        if (found) {
            // Check for horizontal wins
            for (int i = 0; i < 5; i++) {
                int count = 0;
                for (int j = 0; j < 5; j++) {
                    if (board[i][j] == -1) {
                        count++;
                    }
                }
                if (count == 5) {
                    printf("Horizontal win!\n");
                    return 0;
                }
            }

            // Check for vertical wins
            for (int i = 0; i < 5; i++) {
                int count = 0;
                for (int j = 0; j < 5; j++) {
                    if (board[j][i] == -1) {
                        count++;
                    }
                }
                if (count == 5) {
                    printf("Vertical win!\n");
                    return 0;
                }
            }

            // Check for diagonal wins
            int count1 = 0;
            int count2 = 0;
            for (int i = 0; i < 5; i++) {
                if (board[i][i] == -1) {
                    count1++;
                }
                if (board[i][4 - i] == -1) {
                    count2++;
                }
            }
            if (count1 == 5 || count2 == 5) {
                printf("Diagonal win!\n");
                return 0;
            }
        }
    }

    // The player did not win
    printf("Sorry, you did not win.\n");
    return 0;
}