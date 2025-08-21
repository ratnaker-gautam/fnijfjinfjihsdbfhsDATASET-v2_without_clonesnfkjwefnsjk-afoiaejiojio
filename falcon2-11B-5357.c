//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Initialize the board
    int board[20][20] = {0};
    
    // Define the rules of the Game of Life
    int rule_1 = 1;
    int rule_2 = 1;
    int rule_3 = 1;
    
    // Loop until the user decides to exit
    while (1) {
        // Print the current state of the board
        printf("Current state of the board:\n");
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 20; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
        
        // Ask the user for the next state of the board
        printf("Enter the next state of the board:\n");
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 20; j++) {
                printf("Enter the cell at (%d, %d): ", i, j);
                int cell = scanf("%d", &board[i][j]);
                if (cell!= 0) {
                    printf("Error: Invalid input\n");
                    continue;
                }
            }
            printf("\n");
        }
        
        // Calculate the next state of the board
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 20; j++) {
                // Apply rule 1
                if (board[i][j] == 1) {
                    int live_neighbors = 0;
                    for (int k = -1; k <= 1; k++) {
                        for (int l = -1; l <= 1; l++) {
                            int x = i + k;
                            int y = j + l;
                            if (x >= 0 && x < 20 && y >= 0 && y < 20) {
                                live_neighbors += board[x][y];
                            }
                        }
                    }
                    if (live_neighbors < 2 || live_neighbors > 3) {
                        board[i][j] = 0;
                    }
                }
                
                // Apply rule 2
                if (board[i][j] == 0) {
                    int live_neighbors = 0;
                    for (int k = -1; k <= 1; k++) {
                        for (int l = -1; l <= 1; l++) {
                            int x = i + k;
                            int y = j + l;
                            if (x >= 0 && x < 20 && y >= 0 && y < 20) {
                                live_neighbors += board[x][y];
                            }
                        }
                    }
                    if (live_neighbors == 3) {
                        board[i][j] = 1;
                    }
                }
            }
        }
        
        // Print the next state of the board
        printf("Next state of the board:\n");
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 20; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
        
        // Ask the user if they want to continue
        printf("Do you want to continue? (y/n): ");
        char input;
        scanf("%c", &input);
        if (input!= 'y') {
            break;
        }
    }
    
    // Free the memory allocated for the board
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            free(board[i][j]);
        }
        free(board[i]);
    }
    free(board);
    
    return 0;
}