//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i, j, op_pos, num_pos, flag = 0;
    double result = 0, num1 = 0, num2 = 0;

    printf("Enter an expression: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Parse the expression
    for (i = 0; buffer[i] != '\0'; i++)
    {
        // Check for operators
        if (buffer[i] == '+' || buffer[i] == '-' || buffer[i] == '*' || buffer[i] == '/')
        {
            op_pos = i;
            num_pos = i - 1;
            flag = 1;
        }

        // Check for numbers
        if (buffer[i] >= '0' && buffer[i] <= '9')
        {
            num1 = num1 * 10 + buffer[i] - '0';
            num_pos = i;
        }
    }

    // Calculate the result
    if (flag)
    {
        num2 = num1;
        num1 = 0;
        for (i = op_pos + 1; buffer[i] != '\0'; i++)
        {
            switch (buffer[i])
            {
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
                    result = num1 / num2;
                    break;
            }

            num2 = num1;
            num1 = result;
        }

        // Print the result
        printf("The result is: %.2lf\n", result);
    }
    else
    {
        printf("Invalid expression.\n");
    }

    return 0;
}