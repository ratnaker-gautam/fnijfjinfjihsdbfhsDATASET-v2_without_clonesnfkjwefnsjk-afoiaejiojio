//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000
#define MIN_NUMBER -1000
#define MAX_NUMBER 1000

// Function to generate a random number within the given range
int getRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to perform arithmetic operations on two numbers
int performOperation(int num1, int num2, char operation) {
    switch(operation) {
        case '+':
            return num1 + num2;
        case '-':
            return num1 - num2;
        case '*':
            return num1 * num2;
        case '/':
            if(num2 == 0) {
                printf("Error: Division by zero\n");
                exit(1);
            }
            return num1 / num2;
        default:
            printf("Invalid operation\n");
            exit(1);
    }
}

int main() {
    srand(time(NULL));

    // Generate random numbers
    int numbers[MAX_NUMBERS];
    for(int i=0; i<MAX_NUMBERS; i++) {
        numbers[i] = getRandomNumber(MIN_NUMBER, MAX_NUMBER);
    }

    // Perform arithmetic operations
    int num1, num2, result;
    char operation;

    printf("Enter the operation (+, -, *, /): ");
    scanf("%c", &operation);

    printf("Enter the first number: ");
    scanf("%d", &num1);

    printf("Enter the second number: ");
    scanf("%d", &num2);

    result = performOperation(num1, num2, operation);
    printf("Result: %d\n", result);

    return 0;
}