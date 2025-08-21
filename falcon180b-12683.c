//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9

int main() {
    int sudoku[MAX_SIZE][MAX_SIZE];
    int i, j, k, count = 0;
    int flag = 0;
    int num;
    
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            sudoku[i][j] = rand() % 9 + 1;
        }
    }
    
    printf("Unsolved Sudoku:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
    
    while (count < MAX_SIZE * MAX_SIZE) {
        i = rand() % MAX_SIZE;
        j = rand() % MAX_SIZE;
        if (sudoku[i][j] == 0) {
            count++;
            for (k = 0; k < MAX_SIZE; k++) {
                if (sudoku[i][k] == 0) {
                    sudoku[i][j] = sudoku[i][k];
                    sudoku[i][k] = 0;
                    break;
                }
            }
        }
    }
    
    printf("\nSolved Sudoku:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
    
    return 0;
}