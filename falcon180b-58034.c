//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the sum of n terms of a geometric series
double geometric_sum(double a, int n) {
    return a * (1 - pow(1 + 1/a, n));
}

// Function to calculate the nth Fibonacci number
int fibonacci(int n) {
    if (n == 0 || n == 1)
        return n;
    else
        return fibonacci(n-1) + fibonacci(n-2);
}

// Function to calculate the nth prime number
int prime(int n) {
    int i, count = 0;
    for (i = 2; i <= n; i++) {
        if (n % i == 0) {
            count++;
            break;
        }
    }
    if (count == 0)
        return n;
    else
        return prime(n+1);
}

int main() {
    int n, i;
    double a, result;
    printf("Enter the term to calculate:\n");
    scanf("%d", &n);
    printf("Enter the value of a:\n");
    scanf("%lf", &a);
    switch (n) {
        case 1:
            result = geometric_sum(a, 10);
            printf("The sum of the first 10 terms of the geometric series is %.2lf\n", result);
            break;
        case 2:
            result = fibonacci(n);
            printf("The %dth Fibonacci number is %d\n", n, result);
            break;
        case 3:
            result = prime(n);
            printf("The %dth prime number is %d\n", n, result);
            break;
        default:
            printf("Invalid choice\n");
    }
    return 0;
}