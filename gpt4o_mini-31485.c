//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_FIB 100

// Function to generate Fibonacci sequence
void generateFibonacci(int *fib, int n) {
    fib[0] = 0;
    fib[1] = 1;
    for (int i = 2; i < n; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
    }
}

// Function to print the Fibonacci sequence in a spiral pattern
void printFibonacciSpiral(int *fib, int n) {
    int spiral_size = 2 * n;
    int spiral[spiral_size][spiral_size];

    // Initialize the spiral matrix
    for (int i = 0; i < spiral_size; i++) {
        for (int j = 0; j < spiral_size; j++) {
            spiral[i][j] = -1; // -1 indicates empty
        }
    }

    int x = spiral_size / 2, y = spiral_size / 2; // Starting position
    spiral[x][y] = fib[0]; // Place the first Fibonacci number
    int direction = 0; // 0=right, 1=down, 2=left, 3=up
    
    for (int i = 1; i < n; i++) {
        // Move in current direction
        if (direction == 0) y++; // Move right
        else if (direction == 1) x++; // Move down
        else if (direction == 2) y--; // Move left
        else if (direction == 3) x--; // Move up

        spiral[x][y] = fib[i]; // Place the Fibonacci number
        // Change direction if next position is occupied
        if (i < n - 1) {
            int next_x = x, next_y = y;
            if (direction == 0) next_y++;
            else if (direction == 1) next_x++;
            else if (direction == 2) next_y--;
            else if (direction == 3) next_x--;

            if (spiral[next_x][next_y] != -1) {
                direction = (direction + 1) % 4; // Change direction
                if (direction == 0) y++; // Move right
                else if (direction == 1) x++; // Move down
                else if (direction == 2) y--; // Move left
                else if (direction == 3) x--; // Move up
            }
        }
    }

    // Print the spiral
    for (int i = 0; i < spiral_size; i++) {
        for (int j = 0; j < spiral_size; j++) {
            if (spiral[i][j] != -1) {
                printf("%3d ", spiral[i][j]);
            } else {
                printf("    "); // Empty space
            }
        }
        printf("\n");
    }
}

int main() {
    int n;
    printf("Enter the number of Fibonacci numbers to generate (limit %d): ", MAX_FIB);
    scanf("%d", &n);

    if (n > MAX_FIB) {
        printf("Limit exceeded! Please choose a number less than or equal to %d.\n", MAX_FIB);
        return 1;
    }

    int *fib = (int *)malloc(n * sizeof(int));
    generateFibonacci(fib, n);
    printf("\nFibonacci Sequence:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", fib[i]);
    }
    printf("\n\nVisualizing the Fibonacci Sequence in Spiral Form:\n");
    printFibonacciSpiral(fib, n);

    free(fib);
    return 0;
}