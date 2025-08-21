//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 9

int main() {
    int puzzle[MAX_SIZE][MAX_SIZE];
    int i, j;
    int flag = 0;

    // Initialize the puzzle with zeros
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            puzzle[i][j] = 0;
        }
    }

    // Read input from user
    printf("Enter the Sudoku puzzle:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            scanf("%d", &puzzle[i][j]);
        }
    }

    // Solve the Sudoku puzzle
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (puzzle[i][j] == 0) {
                flag = 1;
                for (int k = 1; k <= MAX_SIZE; k++) {
                    if (puzzle[i][(j / k) * k] == 0 && puzzle[(i / k) * k][j] == 0 && puzzle[(i / MAX_SIZE) * MAX_SIZE + (j / k) * k] == 0) {
                        puzzle[i][j] = k;
                    }
                }
            }
        }
    }

    // Print the solution
    printf("\nThe solution of the Sudoku puzzle is:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", puzzle[i][j]);
        }
        printf("\n");
    }

    return 0;
}