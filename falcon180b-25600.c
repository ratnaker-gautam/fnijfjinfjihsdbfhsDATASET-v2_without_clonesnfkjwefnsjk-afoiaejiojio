//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000
#define MAX_OPERATORS 1000

int main()
{
    srand(time(NULL));

    // Generate random numbers
    double numbers[MAX_NUMBERS];
    for (int i = 0; i < MAX_NUMBERS; i++)
    {
        numbers[i] = (double)rand() / RAND_MAX;
    }

    // Generate random operators
    char operators[MAX_OPERATORS];
    for (int i = 0; i < MAX_OPERATORS; i++)
    {
        operators[i] = (char)(rand() % 4);
    }

    // Initialize variables
    double result = 0;
    int num_operators = 0;
    int num_numbers = 0;

    // Generate expression
    while (num_operators < MAX_OPERATORS)
    {
        if (num_numbers == 0)
        {
            result = numbers[num_numbers++];
        }
        else
        {
            int operator_index = rand() % MAX_OPERATORS;
            while (operators[operator_index] == '+' || operators[operator_index] == '-' || operators[operator_index] == '*' || operators[operator_index] == '/')
            {
                operator_index = rand() % MAX_OPERATORS;
            }
            operators[operator_index] = (char)(rand() % 4);
            if (operators[operator_index] == '+')
            {
                result += numbers[num_numbers++];
            }
            else if (operators[operator_index] == '-')
            {
                result -= numbers[num_numbers++];
            }
            else if (operators[operator_index] == '*')
            {
                result *= numbers[num_numbers++];
            }
            else if (operators[operator_index] == '/')
            {
                result /= numbers[num_numbers++];
            }
            num_operators++;
        }
    }

    // Print expression and result
    printf("Expression: ");
    for (int i = 0; i < MAX_OPERATORS; i++)
    {
        if (operators[i]!= '\0')
        {
            printf("%c ", operators[i]);
        }
    }
    printf("Result: %.2f\n", result);

    return 0;
}