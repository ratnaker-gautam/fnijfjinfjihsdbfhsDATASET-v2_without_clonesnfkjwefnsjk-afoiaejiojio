//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int num1, num2, operation, result;
    char op;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Generate random numbers for num1 and num2
    num1 = rand() % 100;
    num2 = rand() % 100;

    // Generate a random arithmetic operation
    operation = rand() % 4;

    // Convert the operation to a character for printing
    switch (operation) {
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

    // Perform the arithmetic operation and store the result
    switch (operation) {
        case 0:
            result = num1 + num2;
            break;
        case 1:
            result = num1 - num2;
            break;
        case 2:
            result = num1 * num2;
            break;
        case 3:
            if (num2 == 0) {
                printf("Error: Division by zero is not allowed!\n");
                return 1;
            }
            result = num1 / num2;
            break;
        default:
            result = 0;
            break;
    }

    // Print the result of the arithmetic operation
    printf("The result of %d %c %d is: %d\n", num1, op, num2, result);

    return 0;
}