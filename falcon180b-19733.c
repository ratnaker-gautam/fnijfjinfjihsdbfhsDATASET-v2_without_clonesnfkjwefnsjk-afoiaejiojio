//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: funny
// C Math Exercise Example Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number within the given range
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to calculate the factorial of a number
int factorial(int n) {
    int result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

// Function to calculate the Fibonacci sequence up to n terms
void fibonacci(int n) {
    int first = 0, second = 1, next = 0;
    printf("Fibonacci sequence up to %d terms:\n", n);
    printf("0 ");
    for (int i = 1; i < n; i++) {
        next = first + second;
        first = second;
        second = next;
        printf("%d ", next);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    
    // Prompt user for input
    int choice;
    printf("Welcome to the C Math Exercise Program!\n\n");
    printf("Please choose an option:\n");
    printf("1. Generate a random number\n");
    printf("2. Calculate the factorial of a number\n");
    printf("3. Calculate the Fibonacci sequence up to n terms\n");
    printf("4. Exit\n");
    scanf("%d", &choice);
    
    // Perform chosen operation
    switch (choice) {
        case 1:
            int min, max;
            printf("Enter the minimum and maximum values for the random number:\n");
            scanf("%d %d", &min, &max);
            printf("Random number between %d and %d: %d\n", min, max, rand_num(min, max));
            break;
        case 2:
            int num;
            printf("Enter a number to calculate its factorial:\n");
            scanf("%d", &num);
            printf("Factorial of %d: %d\n", num, factorial(num));
            break;
        case 3:
            int n;
            printf("Enter the number of terms for the Fibonacci sequence:\n");
            scanf("%d", &n);
            fibonacci(n);
            break;
        case 4:
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid choice, please try again.\n");
    }
    
    return 0;
}