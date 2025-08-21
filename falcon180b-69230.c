//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the sum of squares of first n natural numbers
double sum_of_squares(int n) {
    double sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += i * i;
    }
    return sum;
}

// Function to calculate the factorial of a number
int factorial(int n) {
    int fact = 1;
    for (int i = 1; i <= n; i++) {
        fact *= i;
    }
    return fact;
}

// Function to calculate the nth Fibonacci number using recursion
int fibonacci(int n) {
    if (n == 0 || n == 1) {
        return n;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Function to calculate the nth term of a geometric progression
double geometric_progression(int n, double a, double r) {
    return pow(a, n) * pow(r, n - 1);
}

int main() {
    int n;
    double sum = 0;

    // Calculate sum of squares of first n natural numbers
    printf("Enter a positive integer: ");
    scanf("%d", &n);
    sum = sum_of_squares(n);
    printf("The sum of squares of first %d natural numbers is: %lf\n", n, sum);

    // Calculate factorial of a number
    int num;
    printf("Enter a non-negative integer: ");
    scanf("%d", &num);
    int fact = factorial(num);
    printf("The factorial of %d is: %d\n", num, fact);

    // Calculate nth Fibonacci number using recursion
    int fib_num;
    printf("Enter a non-negative integer: ");
    scanf("%d", &fib_num);
    int fib = fibonacci(fib_num);
    printf("The %dth Fibonacci number is: %d\n", fib_num, fib);

    // Calculate nth term of a geometric progression
    double a, r;
    printf("Enter the first term (a) and common ratio (r) of a geometric progression: ");
    scanf("%lf %lf", &a, &r);
    int term;
    printf("Enter the term number: ");
    scanf("%d", &term);
    double geo_term = geometric_progression(term, a, r);
    printf("The %dth term of the geometric progression is: %lf\n", term, geo_term);

    return 0;
}