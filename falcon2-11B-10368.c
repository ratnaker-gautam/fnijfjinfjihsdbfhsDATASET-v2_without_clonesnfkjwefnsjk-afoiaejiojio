//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Set up the board
    int board[5][5] = {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0}
    };
    
    // Print the board
    printf("-----------------\n");
    for (int i = 0; i < 5; i++) {
        printf("| ");
        for (int j = 0; j < 5; j++) {
            printf("%d ", board[i][j]);
        }
        printf("|\n");
    }
    printf("-----------------\n");
    
    // Generate random numbers
    srand(time(NULL));
    int numbers[10];
    for (int i = 0; i < 10; i++) {
        numbers[i] = rand() % 25 + 1;
    }
    
    // Check for bingo
    int winning_number = numbers[0];
    int matches = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == winning_number) {
                matches++;
            }
        }
    }
    
    if (matches == 5) {
        printf("Bingo!\n");
    }
    
    // Update the board
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == winning_number) {
                board[i][j] = 0;
            } else if (board[i][j] == numbers[0]) {
                board[i][j] = numbers[0];
            } else {
                board[i][j] = " ";
            }
        }
    }
    
    // Print the updated board
    printf("-----------------\n");
    for (int i = 0; i < 5; i++) {
        printf("| ");
        for (int j = 0; j < 5; j++) {
            printf("%d ", board[i][j]);
        }
        printf("|\n");
    }
    printf("-----------------\n");
    
    return 0;
}