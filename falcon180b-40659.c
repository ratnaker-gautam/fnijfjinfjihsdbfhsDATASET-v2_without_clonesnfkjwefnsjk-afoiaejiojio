//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_INPUT_LENGTH 100
#define MAX_OPERATION_LENGTH 20
#define MAX_NUMBER_LENGTH 20
#define MAX_RESULT_LENGTH 40

char input[MAX_INPUT_LENGTH];
char operation[MAX_OPERATION_LENGTH];
char result[MAX_RESULT_LENGTH];

char number1[MAX_NUMBER_LENGTH];
char number2[MAX_NUMBER_LENGTH];

int main() {
    printf("Enter a number: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    sscanf(input, "%s", operation);

    printf("Enter two numbers: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    sscanf(input, "%s %s", number1, number2);

    double num1 = atof(number1);
    double num2 = atof(number2);

    switch(operation[0]) {
        case '+':
            num1 += num2;
            sprintf(result, "%.2f", num1);
            break;
        case '-':
            num1 -= num2;
            sprintf(result, "%.2f", num1);
            break;
        case '*':
            num1 *= num2;
            sprintf(result, "%.2f", num1);
            break;
        case '/':
            if(num2 == 0) {
                printf("Error: Division by zero\n");
                return 1;
            }
            num1 /= num2;
            sprintf(result, "%.2f", num1);
            break;
        case '^':
            num1 = pow(num1, num2);
            sprintf(result, "%.2f", num1);
            break;
        case's':
            num1 = sin(num1);
            sprintf(result, "%.2f", num1);
            break;
        case 'c':
            num1 = cos(num1);
            sprintf(result, "%.2f", num1);
            break;
        case 't':
            num1 = tan(num1);
            sprintf(result, "%.2f", num1);
            break;
        case 'l':
            num1 = log(num1);
            sprintf(result, "%.2f", num1);
            break;
        case 'e':
            num1 = exp(num1);
            sprintf(result, "%.2f", num1);
            break;
        default:
            printf("Error: Invalid operation\n");
            return 1;
    }

    printf("Result: %s\n", result);

    return 0;
}