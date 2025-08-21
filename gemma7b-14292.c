//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE];
int buffer_position = 0;
int buffer_size = 0;

void clear_buffer()
{
    buffer_position = 0;
    buffer_size = 0;
}

void add_to_buffer(char character)
{
    if (buffer_size == MAX_BUFFER_SIZE)
    {
        return;
    }

    buffer[buffer_position++] = character;
    buffer_size++;
}

double evaluate_expression()
{
    char *expression = buffer;
    double result = 0.0;

    // Paranoia! Check for suspicious characters and potential exploits
    if (expression[0] == ' ')
    {
        return -1.0;
    }

    if (expression[buffer_size - 1] != ')')
    {
        return -1.0;
    }

    for (int i = 0; i < buffer_size - 1; i++)
    {
        switch (expression[i])
        {
            case '+':
                result += evaluate_expression() + atof(expression[i + 1]);
                break;
            case '-':
                result -= evaluate_expression() + atof(expression[i + 1]);
                break;
            case '*':
                result *= evaluate_expression() + atof(expression[i + 1]);
                break;
            case '/':
                result /= evaluate_expression() + atof(expression[i + 1]);
                break;
            case '^':
                result = pow(evaluate_expression(), atof(expression[i + 1]));
                break;
            default:
                result += atof(expression[i]);
                break;
        }
    }

    return result;
}

int main()
{
    clear_buffer();
    add_to_buffer('5');
    add_to_buffer('2');
    add_to_buffer('^');
    add_to_buffer('3');
    add_to_buffer(')');

    double result = evaluate_expression();

    if (result != -1.0)
    {
        printf("The result is: %.2lf\n", result);
    }
    else
    {
        printf("Error: Invalid expression.\n");
    }

    return 0;
}