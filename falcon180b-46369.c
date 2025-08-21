//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num1, num2, operator;
    char op;

    printf("Welcome to the Exciting Arithmetic Program!\n");
    printf("Let's generate some random numbers and operators!\n");

    num1 = rand() % 100;
    num2 = rand() % 100;
    operator = rand() % 4;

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

    printf("We have generated the following:\n");
    printf("Number 1: %d\n", num1);
    printf("Number 2: %d\n", num2);
    printf("Operator: %c\n", op);

    int result;
    switch(op) {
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
            if(num2 == 0) {
                printf("Error: Division by zero is not allowed.\n");
                exit(1);
            }
            result = num1 / num2;
            break;
    }

    printf("The result is: %d\n", result);

    return 0;
}