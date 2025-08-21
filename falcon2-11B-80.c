//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 9

typedef struct {
    int numbers[MAX_SIZE];
    int size;
} Sudoku;

void printSudoku(Sudoku* sudoku) {
    printf("Sudoku: \n");
    for (int i = 0; i < sudoku->size; i++) {
        printf("%d", sudoku->numbers[i]);
        if (i!= sudoku->size - 1) {
            printf(" ");
        }
    }
    printf("\n");
}

void solveSudoku(Sudoku* sudoku) {
    int rows, cols;
    rows = cols = 0;
    while (rows < sudoku->size) {
        int empty = 1;
        for (int i = 0; i < sudoku->size; i++) {
            if (sudoku->numbers[i] == 0) {
                empty = 0;
                for (int j = 0; j < sudoku->size; j++) {
                    if (sudoku->numbers[j] == 0 || j == i) {
                        continue;
                    }
                    if ((i / 3) * 3 + j / 3 == (i / 3) * 3 + j / 3 ||
                        (i % 3) * 3 + j % 3 == (i % 3) * 3 + j % 3) {
                        continue;
                    }
                    if (sudoku->numbers[j] == sudoku->numbers[i] ||!empty) {
                        continue;
                    }
                    sudoku->numbers[j] = sudoku->numbers[i];
                    empty = 0;
                    break;
                }
            }
        }
        if (empty) {
            printf("Failed to solve Sudoku\n");
            exit(EXIT_FAILURE);
        }
        rows++;
    }
    printSudoku(sudoku);
}

int main() {
    Sudoku sudoku;
    sudoku.numbers[0] = 2;
    sudoku.numbers[1] = 6;
    sudoku.numbers[2] = 4;
    sudoku.numbers[3] = 7;
    sudoku.numbers[4] = 8;
    sudoku.numbers[5] = 5;
    sudoku.numbers[6] = 0;
    sudoku.numbers[7] = 0;
    sudoku.numbers[8] = 0;
    sudoku.size = 9;
    solveSudoku(&sudoku);
    return 0;
}