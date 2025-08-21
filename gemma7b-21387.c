//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE];

void clear_buffer()
{
    int i;
    for (i = 0; i < MAX_BUFFER_SIZE; i++)
    {
        buffer[i] = '\0';
    }
}

void append_to_buffer(char character)
{
    int i;
    for (i = 0; buffer[i] != '\0'; i++)
    {
        buffer[i + 1] = buffer[i];
    }
    buffer[i + 1] = character;
}

double evaluate_expression()
{
    char operator;
    double operand1, operand2, result;

    operand1 = atof(buffer);
    operator = buffer[0];
    operand2 = atof(buffer + 1);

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
            result = operand1 / operand2;
            break;
        case '^':
            result = pow(operand1, operand2);
            break;
        default:
            result = 0;
            break;
    }

    return result;
}

int main()
{
    char input;
    double result;

    clear_buffer();

    printf("Enter an expression: ");
    scanf("%c", &input);

    append_to_buffer(input);

    result = evaluate_expression();

    printf("The result is: %.2lf\n", result);

    return 0;
}