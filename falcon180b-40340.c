//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to calculate the nth Fibonacci number using recursion
int fibonacci(int n) {
    if (n <= 1)
        return n;
    else
        return fibonacci(n-1) + fibonacci(n-2);
}

// Function to calculate the sum of the first n terms of the Fibonacci series
double fibonacci_sum(int n) {
    int i;
    double sum = 0.0;
    for (i = 0; i < n; i++) {
        sum += fibonacci(i);
    }
    return sum;
}

// Function to calculate the nth prime number
int is_prime(int n) {
    if (n <= 1)
        return 0;
    int i;
    for (i = 2; i <= sqrt(n); i++) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

int main() {
    int n, i, count = 0;
    double pi = 0.0, sum = 0.0;
    time_t start_time, end_time;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Calculate the value of pi using the Monte Carlo method
    for (i = 0; i < 1000000; i++) {
        double x = (double)rand()/RAND_MAX;
        double y = (double)rand()/RAND_MAX;
        if (x*x + y*y <= 1.0)
            count++;
    }
    pi = 4.0*count/1000000.0;

    // Calculate the sum of the first n terms of the Fibonacci series
    printf("Enter the number of terms to sum: ");
    scanf("%d", &n);
    sum = fibonacci_sum(n);

    // Calculate the nth prime number
    printf("Enter a number to check if it's prime: ");
    scanf("%d", &n);
    if (is_prime(n))
        printf("%d is prime.\n", n);
    else
        printf("%d is not prime.\n", n);

    // Calculate the time taken to execute the program
    start_time = clock();
    end_time = clock() - start_time;
    printf("Time taken: %.2fs\n", (double)end_time/CLOCKS_PER_SEC);

    return 0;
}