//Falcon-180B DATASET v1.0 Category: Recursive ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the factorial of a number recursively
long long int factorial(int n) {
    if(n == 0) {
        return 1;
    }
    else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the nth Fibonacci number recursively
long long int fibonacci(int n) {
    if(n == 0 || n == 1) {
        return n;
    }
    else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Function to calculate the sum of the first n even numbers
long long int even_sum(int n) {
    if(n == 0) {
        return 0;
    }
    else {
        return 2 * n + even_sum(n - 1);
    }
}

// Function to calculate the sum of the first n odd numbers
long long int odd_sum(int n) {
    if(n == 0) {
        return 0;
    }
    else {
        return 2 * n - 1 + odd_sum(n - 1);
    }
}

// Function to calculate the sum of the first n natural numbers
long long int natural_sum(int n) {
    if(n == 0) {
        return 0;
    }
    else {
        return n + natural_sum(n - 1);
    }
}

// Function to calculate the sum of the first n cubes
long long int cube_sum(int n) {
    if(n == 0) {
        return 0;
    }
    else {
        return pow(n, 3) + cube_sum(n - 1);
    }
}

int main() {
    int choice, n;
    printf("Enter the number of terms: ");
    scanf("%d", &n);
    printf("Enter your choice:\n1. Factorial\n2. Fibonacci\n3. Sum of first n even numbers\n4. Sum of first n odd numbers\n5. Sum of first n natural numbers\n6. Sum of first n cubes\n");
    scanf("%d", &choice);
    switch(choice) {
        case 1:
            printf("The factorial of %d is %lld\n", n, factorial(n));
            break;
        case 2:
            printf("The %dth Fibonacci number is %lld\n", n, fibonacci(n));
            break;
        case 3:
            printf("The sum of first %d even numbers is %lld\n", n, even_sum(n));
            break;
        case 4:
            printf("The sum of first %d odd numbers is %lld\n", n, odd_sum(n));
            break;
        case 5:
            printf("The sum of first %d natural numbers is %lld\n", n, natural_sum(n));
            break;
        case 6:
            printf("The sum of first %d cubes is %lld\n", n, cube_sum(n));
            break;
        default:
            printf("Invalid choice!\n");
    }
    return 0;
}