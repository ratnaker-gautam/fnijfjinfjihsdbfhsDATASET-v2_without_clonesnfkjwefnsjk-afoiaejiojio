//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

// Function to calculate the sum of squares of first n natural numbers
void sum_of_squares(int n) {
    int i, sum = 0;
    for (i = 1; i <= n; i++) {
        sum += i*i;
    }
    printf("The sum of squares of first %d natural numbers is %d\n", n, sum);
}

// Function to calculate the factorial of a given number using recursion
int factorial(int n) {
    if (n == 0 || n == 1) {
        return 1;
    } else {
        return n * factorial(n-1);
    }
}

int main() {
    int i, j;
    clock_t start, end;

    // Benchmarking for sum_of_squares function
    start = clock();
    for (i = 0; i < 10; i++) {
        sum_of_squares(SIZE);
    }
    end = clock();
    double time_taken = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("Time taken by sum_of_squares function: %lf seconds\n", time_taken);

    // Benchmarking for factorial function
    start = clock();
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            factorial(j);
        }
    }
    end = clock();
    time_taken = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("Time taken by factorial function: %lf seconds\n", time_taken);

    return 0;
}