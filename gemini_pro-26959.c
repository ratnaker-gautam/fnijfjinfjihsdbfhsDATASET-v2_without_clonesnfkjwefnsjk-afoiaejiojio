//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 100

int main() {
    int n;
    printf("Enter the number of Fibonacci numbers to generate: ");
    scanf("%d", &n);

    int fib[MAX_SIZE];
    fib[0] = 0;
    fib[1] = 1;
    for (int i = 2; i < n; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
    }

    printf("The first %d Fibonacci numbers are:\n", n);
    for (int i = 0; i < n; i++) {
        printf("%d  ", fib[i]);
    }

    // Visualize the Fibonacci sequence using a bar chart
    printf("\n\nBar chart representation of the Fibonacci sequence:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < fib[i]; j++) {
            printf("*");
        }
        printf("\n");
    }

    // Visualize the Fibonacci sequence using a spiral
    int side_length = sqrt(n) + 1;
    int spiral[side_length][side_length];
    for (int i = 0; i < side_length; i++) {
        for (int j = 0; j < side_length; j++) {
            spiral[i][j] = 0;
        }
    }

    int row = 0;
    int col = 0;
    int direction = 0; // 0: right, 1: down, 2: left, 3: up
    for (int i = 0; i < n; i++) {
        spiral[row][col] = fib[i];
        switch (direction) {
            case 0:
                if (col < side_length - 1 && spiral[row][col + 1] == 0) {
                    col++;
                } else {
                    direction = 1;
                    row++;
                }
                break;
            case 1:
                if (row < side_length - 1 && spiral[row + 1][col] == 0) {
                    row++;
                } else {
                    direction = 2;
                    col--;
                }
                break;
            case 2:
                if (col > 0 && spiral[row][col - 1] == 0) {
                    col--;
                } else {
                    direction = 3;
                    row--;
                }
                break;
            case 3:
                if (row > 0 && spiral[row - 1][col] == 0) {
                    row--;
                } else {
                    direction = 0;
                    col++;
                }
                break;
        }
    }

    printf("\n\nSpiral representation of the Fibonacci sequence:\n");
    for (int i = 0; i < side_length; i++) {
        for (int j = 0; j < side_length; j++) {
            printf("%3d ", spiral[i][j]);
        }
        printf("\n");
    }

    return 0;
}