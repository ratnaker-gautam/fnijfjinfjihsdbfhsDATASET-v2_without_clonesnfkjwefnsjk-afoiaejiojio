//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num1, num2, operator;
    char op;

    // Generate random numbers
    num1 = rand() % 100;
    num2 = rand() % 100;

    // Choose a random operator
    operator = rand() % 4;

    // Convert operator to character
    switch(operator) {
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
    }

    // Perform arithmetic operation
    int result;
    switch(operator) {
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
            if(num2 == 0) {
                printf("Error: Division by zero\n");
                exit(1);
            }
            result = num1 / num2;
            break;
    }

    // Display result
    printf("Random arithmetic problem:\n");
    printf("%.2d %c %.2d = %.2d\n", num1, op, num2, result);

    return 0;
}