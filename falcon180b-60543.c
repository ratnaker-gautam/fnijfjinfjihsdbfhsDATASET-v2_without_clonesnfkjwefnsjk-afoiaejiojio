//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the factorial of a number using recursion
long long factorial(int n) {
    if (n == 0)
        return 1;
    else
        return n * factorial(n - 1);
}

int main() {
    int n;

    // Ask the user for the value of n
    printf("Enter the value of n: ");
    scanf("%d", &n);

    // Calculate the sum of the series 1 + 1/2 + 1/3 +... + 1/n
    double sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += 1.0 / i;
    }

    // Calculate the factorial of n
    long long fact = factorial(n);

    // Calculate the binomial coefficient of n choose 2
    long long binom = fact / (2 * factorial(n - 2));

    // Calculate the nth root of 2
    double root2 = pow(2, 1.0 / n);

    // Calculate the nth root of 3
    double root3 = pow(3, 1.0 / n);

    // Calculate the nth root of 5
    double root5 = pow(5, 1.0 / n);

    // Calculate the nth root of 7
    double root7 = pow(7, 1.0 / n);

    // Calculate the nth root of 11
    double root11 = pow(11, 1.0 / n);

    // Calculate the nth root of 13
    double root13 = pow(13, 1.0 / n);

    // Print the results
    printf("The sum of the series 1 + 1/2 + 1/3 +... + 1/n is: %lf\n", sum);
    printf("The factorial of %d is: %lld\n", n, fact);
    printf("The binomial coefficient of %d choose 2 is: %lld\n", n, binom);
    printf("The nth root of 2 is: %lf\n", root2);
    printf("The nth root of 3 is: %lf\n", root3);
    printf("The nth root of 5 is: %lf\n", root5);
    printf("The nth root of 7 is: %lf\n", root7);
    printf("The nth root of 11 is: %lf\n", root11);
    printf("The nth root of 13 is: %lf\n", root13);

    return 0;
}