//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char *argv[])
{
    if (argc != 4)
    {
        printf("Usage: %s <operand1> <operator> <operand2>\n", argv[0]);
        return 1;
    }

    double operand1 = atof(argv[1]);
    double operand2 = atof(argv[3]);
    char operator = argv[2][0];

    double result;

    switch (operator)
    {
    case '+':
        result = operand1 + operand2;
        break;
    case '-':
        result = operand1 - operand2;
        break;
    case '*':
        result = operand1 * operand2;
        break;
    case '/':
        if (operand2 == 0)
        {
            printf("Error: division by zero\n");
            return 1;
        }
        result = operand1 / operand2;
        break;
    case '^':
        result = pow(operand1, operand2);
        break;
    case 's':
        result = sin(operand1);
        break;
    case 'c':
        result = cos(operand1);
        break;
    case 't':
        result = tan(operand1);
        break;
    default:
        printf("Error: invalid operator\n");
        return 1;
    }

    printf("Result: %f\n", result);
    return 0;
}