//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate factorial of a number
int factorial(int n) {
    int result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

// Function to calculate sum of series
double series(int n, double a, double r) {
    return a * (1 - pow(r, n)) / (1 - r);
}

// Function to calculate product of a range of numbers
int product(int start, int end) {
    int product = 1;
    for (int i = start; i <= end; i++) {
        product *= i;
    }
    return product;
}

int main() {
    int n, a, r, start, end;
    double result;

    printf("Enter the number of terms: ");
    scanf("%d", &n);

    printf("Enter the first term: ");
    scanf("%d", &a);

    printf("Enter the common ratio: ");
    scanf("%lf", &r);

    printf("Enter the starting value: ");
    scanf("%d", &start);

    printf("Enter the ending value: ");
    scanf("%d", &end);

    result = series(n, a, r);
    printf("The sum of the series is: %.2lf\n", result);

    result = product(start, end);
    printf("The product of the range of numbers is: %d\n", result);

    return 0;
}