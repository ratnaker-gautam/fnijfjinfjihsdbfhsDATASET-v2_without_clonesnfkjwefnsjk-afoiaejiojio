//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {

    char input[100];
    int i = 0;
    double num1, num2, result;
    char operator;

    printf("Welcome to the Scientific Calculator!\n");
    printf("Enter your expression in the format: num1 operator num2\n");
    printf("Supported operators are: + - * / ^ \n");

    while(scanf("%s", input)!= EOF) {
        if(input[0] == 'q' || input[0] == 'Q') {
            printf("Exiting program...\n");
            break;
        }

        if(i == 0) {
            num1 = atof(input);
            i++;
        } else if(i == 1) {
            operator = input[0];
            i++;
        } else if(i == 2) {
            num2 = atof(input);
            i = 0;
        } else {
            printf("Error: Invalid input. Please try again.\n");
            i = 0;
        }
    }

    switch(operator) {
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
                printf("Error: Division by zero.\n");
            } else {
                result = num1 / num2;
            }
            break;
        case '^':
            result = pow(num1, num2);
            break;
        default:
            printf("Error: Invalid operator. Please try again.\n");
            break;
    }

    printf("Result: %.2f\n", result);

    return 0;
}