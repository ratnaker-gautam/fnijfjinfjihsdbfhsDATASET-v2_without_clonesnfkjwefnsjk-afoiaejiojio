//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: high level of detail
#include <stdio.h>
#include <math.h>

// Define a function to calculate the factorial of a number
long long factorial(int n) {
    long long result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

// Define a function to calculate the nth Fibonacci number
long long fibonacci(int n) {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return fibonacci(n-1) + fibonacci(n-2);
    }
}

// Define a function to calculate the sum of the series 1 + 1/2 + 1/3 +... + 1/n
double harmonic(int n) {
    double sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += 1.0/i;
    }
    return sum;
}

// Define a function to calculate the nth prime number
int prime(int n) {
    int count = 0;
    int num = 2;
    while (count < n) {
        if (isPrime(num)) {
            count++;
        }
        num++;
    }
    return num-1;
}

// Define a function to check if a number is prime
int isPrime(int num) {
    if (num <= 1) {
        return 0;
    }
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Define a function to calculate the nth root of a number
double nthRoot(double num, int n) {
    return pow(num, 1.0/n);
}

int main() {
    // Test the factorial function
    printf("Factorial of 5 is %lld\n", factorial(5));

    // Test the Fibonacci function
    printf("The 10th Fibonacci number is %lld\n", fibonacci(10));

    // Test the harmonic function
    printf("The sum of the first 10 harmonic numbers is %.2f\n", harmonic(10));

    // Test the prime function
    printf("The 10th prime number is %d\n", prime(10));

    // Test the isPrime function
    printf("Is 17 prime? %d\n", isPrime(17));

    // Test the nthRoot function
    printf("The cube root of 27 is %.2f\n", nthRoot(27, 3));

    return 0;
}