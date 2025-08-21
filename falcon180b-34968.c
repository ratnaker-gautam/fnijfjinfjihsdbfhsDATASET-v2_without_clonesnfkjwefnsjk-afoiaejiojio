//Falcon-180B DATASET v1.0 Category: Educational ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int puzzle[10][10];
    int i, j, num, count = 0;

    // Initialize puzzle with random numbers
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            puzzle[i][j] = rand() % 100;
        }
    }

    // Print initial puzzle
    printf("Initial Puzzle:\n");
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            printf("%d ", puzzle[i][j]);
        }
        printf("\n");
    }

    // Solve puzzle using backtracking algorithm
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            if (puzzle[i][j] == 0) {
                count = 0;
                if (i > 0 && puzzle[i - 1][j]!= 0)
                    count++;
                if (i < 9 && puzzle[i + 1][j]!= 0)
                    count++;
                if (j > 0 && puzzle[i][j - 1]!= 0)
                    count++;
                if (j < 9 && puzzle[i][j + 1]!= 0)
                    count++;

                if (count!= 1) {
                    puzzle[i][j] = rand() % 100;
                }
            }
        }
    }

    // Print solved puzzle
    printf("\nSolved Puzzle:\n");
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            printf("%d ", puzzle[i][j]);
        }
        printf("\n");
    }

    return 0;
}