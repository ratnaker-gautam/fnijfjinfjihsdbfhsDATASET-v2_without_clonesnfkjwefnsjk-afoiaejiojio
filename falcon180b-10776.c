//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: mathematical
#include <stdio.h>
#include <math.h>

// Define a function to calculate the factorial of a number
long long int factorial(int n) {
    long long int result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}

// Define a function to calculate the nth Fibonacci number
long long int fibonacci(int n) {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return fibonacci(n-1) + fibonacci(n-2);
    }
}

// Define a function to calculate the sum of a series using the formula for geometric series
double geometric_series_sum(double a, double r, int n) {
    return a * (1 - pow(r, n)) / (1 - r);
}

// Define a function to calculate the sum of a series using the formula for arithmetic series
double arithmetic_series_sum(double a, double d, int n) {
    return n * (2 * a + (n-1) * d) / 2;
}

int main() {
    // Test the factorial function
    printf("Factorial of 5 is %lld\n", factorial(5));

    // Test the Fibonacci function
    int n;
    printf("Enter the value of n: ");
    scanf("%d", &n);
    printf("The %dth Fibonacci number is %lld\n", n, fibonacci(n));

    // Test the geometric series sum function
    double a, r, sum;
    printf("Enter the first term (a): ");
    scanf("%lf", &a);
    printf("Enter the common ratio (r): ");
    scanf("%lf", &r);
    printf("Enter the number of terms (n): ");
    scanf("%d", &n);
    sum = geometric_series_sum(a, r, n);
    printf("The sum of the geometric series is %lf\n", sum);

    // Test the arithmetic series sum function
    double first_term, common_difference, sum_of_series;
    printf("Enter the first term (a): ");
    scanf("%lf", &first_term);
    printf("Enter the common difference (d): ");
    scanf("%lf", &common_difference);
    printf("Enter the number of terms (n): ");
    scanf("%d", &n);
    sum_of_series = arithmetic_series_sum(first_term, common_difference, n);
    printf("The sum of the arithmetic series is %lf\n", sum_of_series);

    return 0;
}