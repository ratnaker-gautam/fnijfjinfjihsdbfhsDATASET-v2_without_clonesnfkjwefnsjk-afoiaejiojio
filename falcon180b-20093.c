//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM 100
#define MAX_OPERATORS 5
#define OPERATORS "+-*/^"

int main() {
    int num1, num2, result;
    char operator;
    int numCount = 0;
    int operatorCount = 0;
    int i;

    // Initialize random seed
    srand(time(NULL));

    // Generate random numbers
    for (i = 0; i < MAX_NUM; i++) {
        num1 = rand() % 100;
        printf("Random number %d: %d\n", i+1, num1);
    }

    // Get user input for operation and number of operands
    printf("Enter the number of operands (1 to %d): ", MAX_NUM);
    scanf("%d", &numCount);
    printf("Enter the operation (%s): ", OPERATORS);
    scanf("%c", &operator);

    // Generate random numbers based on user input
    for (i = 0; i < numCount; i++) {
        num1 = rand() % 100;
        printf("Random number %d: %d\n", i+1, num1);
    }

    // Perform operation on numbers
    switch (operator) {
        case '+':
            result = num1 + num2;
            break;
        case '-':
            result = num1 - num2;
            break;
        case '*':
            result = num1 * num2;
            break;
        case '/':
            if (num2 == 0) {
                printf("Error: Division by zero\n");
                return 1;
            }
            result = num1 / num2;
            break;
        case '^':
            result = pow(num1, num2);
            break;
        default:
            printf("Error: Invalid operation\n");
            return 1;
    }

    // Print result
    printf("Result: %d\n", result);

    return 0;
}