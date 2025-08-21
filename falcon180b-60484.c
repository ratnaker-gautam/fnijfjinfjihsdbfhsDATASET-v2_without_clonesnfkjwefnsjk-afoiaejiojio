//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int num1, num2, operator, result;
    char op;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Generate two random integers between 1 and 100
    num1 = rand() % 100 + 1;
    num2 = rand() % 100 + 1;

    // Generate a random arithmetic operator
    operator = rand() % 4;

    // Convert the operator to a character for printing
    switch (operator) {
        case 0:
            op = '+';
            break;
        case 1:
            op = '-';
            break;
        case 2:
            op = '*';
            break;
        case 3:
            op = '/';
            break;
        default:
            op = '?';
            break;
    }

    // Perform the arithmetic operation and print the result
    switch (operator) {
        case 0:
            result = num1 + num2;
            printf("%d + %d = %d\n", num1, num2, result);
            break;
        case 1:
            result = num1 - num2;
            printf("%d - %d = %d\n", num1, num2, result);
            break;
        case 2:
            result = num1 * num2;
            printf("%d * %d = %d\n", num1, num2, result);
            break;
        case 3:
            if (num2 == 0) {
                printf("Division by zero is not allowed.\n");
            } else {
                result = num1 / num2;
                printf("%d / %d = %d\n", num1, num2, result);
            }
            break;
        default:
            printf("Invalid operator: %c\n", op);
            break;
    }

    return 0;
}