//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_FIB_NUM 100

// Function to calculate the nth Fibonacci number
int fibonacci(int n) {
    if (n <= 1) {
        return n;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Function to calculate the sum of the first n Fibonacci numbers
int fibonacci_sum(int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += fibonacci(i);
    }
    return sum;
}

// Function to print the first n Fibonacci numbers
void print_fibonacci(int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", fibonacci(i));
    }
    printf("\n");
}

// Function to print the sum of the first n Fibonacci numbers
void print_fibonacci_sum(int n) {
    printf("The sum of the first %d Fibonacci numbers is %d\n", n, fibonacci_sum(n));
}

// Function to generate a random Fibonacci number
int random_fibonacci() {
    int n = rand() % MAX_FIB_NUM;
    return fibonacci(n);
}

// Function to generate a random Fibonacci sequence of length n
void random_fibonacci_sequence(int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", random_fibonacci());
    }
    printf("\n");
}

// Function to generate a Fibonacci spiral
void fibonacci_spiral(int n) {
    int width = 2 * n - 1;
    int height = 2 * n - 1;
    int matrix[width][height];

    // Initialize the matrix with zeros
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            matrix[i][j] = 0;
        }
    }

    // Calculate the Fibonacci numbers and store them in the matrix
    int x = width / 2;
    int y = height / 2;
    matrix[x][y] = 1;
    for (int i = 1; i <= n; i++) {
        // Move up and to the left
        x -= i;
        y -= i;
        if (x >= 0 && y >= 0) {
            matrix[x][y] = fibonacci(i);
        }

        // Move down and to the right
        x += i + 1;
        y += i + 1;
        if (x < width && y < height) {
            matrix[x][y] = fibonacci(i);
        }

        // Move up and to the right
        x -= i;
        y += i + 1;
        if (x >= 0 && y < height) {
            matrix[x][y] = fibonacci(i);
        }

        // Move down and to the left
        x += i + 1;
        y -= i;
        if (x < width && y >= 0) {
            matrix[x][y] = fibonacci(i);
        }
    }

    // Print the matrix
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Print the first 10 Fibonacci numbers
    printf("The first 10 Fibonacci numbers are:\n");
    print_fibonacci(10);

    // Print the sum of the first 10 Fibonacci numbers
    printf("The sum of the first 10 Fibonacci numbers is: %d\n", fibonacci_sum(10));

    // Generate a random Fibonacci number
    int random_fib = random_fibonacci();
    printf("A random Fibonacci number is: %d\n", random_fib);

    // Generate a random Fibonacci sequence of length 10
    printf("A random Fibonacci sequence of length 10 is:\n");
    random_fibonacci_sequence(10);

    // Generate a Fibonacci spiral of size 10
    printf("A Fibonacci spiral of size 10 is:\n");
    fibonacci_spiral(10);

    return 0;
}