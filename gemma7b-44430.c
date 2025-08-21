//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char buffer[1024];
    int i = 0;
    long long number = 0;
    long long exponent = 0;
    char operator = '\0';

    while (1)
    {
        printf("Enter an expression: ");
        fgets(buffer, 1024, stdin);

        for (i = 0; buffer[i] != '\0'; i++)
        {
            if (buffer[i] >= 'a' && buffer[i] <= 'z')
            {
                printf("Error: Invalid character.\n");
                return 1;
            }
            else if (buffer[i] >= '0' && buffer[i] <= '9')
            {
                if (operator == '\0')
                {
                    number = number * 10 + buffer[i] - '0';
                }
                else
                {
                    exponent = exponent * 10 + buffer[i] - '0';
                }
            }
            else if (buffer[i] == '+')
            {
                operator = '+';
            }
            else if (buffer[i] == '-')
            {
                operator = '-';
            }
            else if (buffer[i] == '*')
            {
                operator = '*';
            }
            else if (buffer[i] == '/')
            {
                operator = '/';
            }
            else if (buffer[i] == '^')
            {
                operator = '^';
            }
            else if (buffer[i] == '=')
            {
                long long result = 0;

                switch (operator)
                {
                    case '+':
                        result = number + exponent;
                        break;
                    case '-':
                        result = number - exponent;
                        break;
                    case '*':
                        result = number * exponent;
                        break;
                    case '/':
                        if (exponent == 0)
                        {
                            printf("Error: Cannot divide by zero.\n");
                            return 1;
                        }
                        result = number / exponent;
                        break;
                    case '^':
                        result = number ^ exponent;
                        break;
                }

                printf("Result: %lld\n", result);
                return 0;
            }
        }

        printf("Error: Invalid expression.\n");
        return 1;
    }
}