//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: safe
#include <stdio.h>
#include <stdlib.h>

// Function to calculate the factorial of a given number
int factorial(int n) {
    int result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}

// Function to calculate the Fibonacci series up to a given number of terms
void fibonacci(int n) {
    int first = 0, second = 1, next = 0;
    printf("Fibonacci series up to %d terms:\n", n);
    printf("0 1 ");
    for (int i = 2; i < n; i++) {
        next = first + second;
        first = second;
        second = next;
        printf("%d ", next);
    }
}

int main() {
    int choice;

    // Display menu options
    printf("Enter your choice:\n");
    printf("1. Factorial\n");
    printf("2. Fibonacci series\n");
    printf("3. Exit\n");
    scanf("%d", &choice);

    // Perform chosen operation
    switch (choice) {
        case 1:
            int num;
            printf("Enter a number to calculate its factorial: ");
            scanf("%d", &num);
            printf("Factorial of %d is %d\n", num, factorial(num));
            break;
        case 2:
            int terms;
            printf("Enter the number of terms for the Fibonacci series: ");
            scanf("%d", &terms);
            fibonacci(terms);
            break;
        case 3:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice!\n");
    }

    return 0;
}