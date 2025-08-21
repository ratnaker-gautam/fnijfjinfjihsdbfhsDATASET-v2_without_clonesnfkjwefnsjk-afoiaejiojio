//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    char input[100];
    double num1, num2, result;
    char operation;

    while(1) {
        printf("Enter the expression: ");
        scanf("%[^\n]", input);

        if(strcmp(input, "exit") == 0) {
            break;
        }

        num1 = atof(input);

        printf("Enter the operator: ");
        scanf(" %c", &operation);

        scanf(" %[^\n]", input);
        num2 = atof(input);

        switch(operation) {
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
                    printf("Error: Division by zero\n");
                    continue;
                }
                result = num1 / num2;
                break;
            case '^':
                result = pow(num1, num2);
                break;
            case's':
                result = sin(num1);
                break;
            case 'c':
                result = cos(num1);
                break;
            case 't':
                result = tan(num1);
                break;
            case 'l':
                result = log(num1);
                break;
            case 'n':
                result = num1 * num2;
                break;
            default:
                printf("Error: Invalid operator\n");
                continue;
        }

        printf("Result: %.2f\n", result);
    }

    return 0;
}