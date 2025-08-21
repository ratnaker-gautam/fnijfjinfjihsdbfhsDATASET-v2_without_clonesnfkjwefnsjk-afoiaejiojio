//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void printPyramid(int n) {
    printf("\nFibonacci Pyramid:\n");
    int a = 0, b = 1, c;
    for (int i = 0; i < n; i++) {
        c = a + b;
        a = b;
        b = c;
        
        for (int j = 0; j < n - i; j++) {
            printf(" ");
        }
        printf("%d\n", c);
        sleep(1);
    }
}

void printSpiral(int n) {
    printf("\nFibonacci Spiral:\n");
    
    // Prepare an array to hold Fibonacci numbers
    int* fibArray = (int*)malloc(n * sizeof(int));
    int a = 0, b = 1, c;

    for (int i = 0; i < n; i++) {
        fibArray[i] = a;
        c = a + b;
        a = b;
        b = c;
    }
    
    int spiralSize = n * 2; // Size of the spiral matrix
    int spiral[spiralSize][spiralSize];

    // Initialize the spiral with zeros
    for (int i = 0; i < spiralSize; i++)
        for (int j = 0; j < spiralSize; j++)
            spiral[i][j] = 0;

    int top = 0, bottom = spiralSize - 1;
    int left = 0, right = spiralSize - 1;

    int nextFibIndex = 0;
    
    while (top <= bottom && left <= right) {
        for (int i = left; i <= right; i++)
            spiral[top][i] = fibArray[nextFibIndex++ % n];
        top++;

        for (int i = top; i <= bottom; i++)
            spiral[i][right] = fibArray[nextFibIndex++ % n];
        right--;

        if (top <= bottom) {
            for (int i = right; i >= left; i--)
                spiral[bottom][i] = fibArray[nextFibIndex++ % n];
            bottom--;
        }

        if (left <= right) {
            for (int i = bottom; i >= top; i--)
                spiral[i][left] = fibArray[nextFibIndex++ % n];
            left++;
        }
    }

    // Print the spiral
    for (int i = 0; i < spiralSize; i++) {
        for (int j = 0; j < spiralSize; j++) {
            printf("%2d ", spiral[i][j]);
        }
        printf("\n");
        sleep(1); // Pause for effect
    }

    free(fibArray);
}

int main() {
    int n;

    printf("Enter the number of Fibonacci terms to visualize: ");
    scanf("%d", &n);

    printPyramid(n);
    printSpiral(n);

    return 0;
}