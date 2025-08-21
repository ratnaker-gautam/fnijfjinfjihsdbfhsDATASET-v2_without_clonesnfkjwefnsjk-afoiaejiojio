//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

long long factorial(int n);
void displayResult(int n, long long result);
void promptUser();
int getUserInput();

int main() {
    int number;
    long long result;

    promptUser();
    number = getUserInput();

    if (number >= 0) {
        result = factorial(number);
        displayResult(number, result);
    } else {
        printf("Negative numbers do not have a factorial.\n");
    }

    return 0;
}

// Recursive function to calculate factorial
long long factorial(int n) {
    if (n == 0 || n == 1) {
        return 1; // Base case
    } else {
        return n * factorial(n - 1); // Recursive case
    }
}

// Function to display the result
void displayResult(int n, long long result) {
    printf("The factorial of %d is %lld.\n", n, result);
}

// Function to prompt user for input
void promptUser() {
    printf("Welcome to the Factorial Calculator!\n");
    printf("Please enter a non-negative integer to calculate its factorial:\n");
}

// Function to get user input
int getUserInput() {
    int number;
    char buffer[100];

    while (1) {
        printf("> ");
        fgets(buffer, sizeof(buffer), stdin);
        
        // Check if the input is a valid integer
        char *endptr;
        number = strtol(buffer, &endptr, 10);
        if (endptr == buffer || *endptr != '\n') {
            printf("Invalid input. Please enter a non-negative integer.\n");
        } else {
            break;
        }
    }

    return number;
}