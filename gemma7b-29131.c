//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char str[1024];
    int i = 0;
    int state = 0;
    char current_symbol = '\0';

    printf("Enter a C syntax expression: ");
    fgets(str, 1024, stdin);

    while (str[i] != '\0')
    {
        switch (state)
        {
            case 0:
                if (str[i] == '{' || str[i] == '}')
                {
                    state = 1;
                    current_symbol = str[i];
                }
                else if (str[i] == ')')
                {
                    state = 2;
                    current_symbol = str[i];
                }
                else if (str[i] == '"')
                {
                    state = 3;
                    current_symbol = str[i];
                }
                else if (str[i] == ' ')
                {
                    state = 0;
                }
                else
                {
                    state = 0;
                    printf("Error: Invalid syntax.\n");
                    exit(1);
                }
                break;

            case 1:
                if (str[i] == '}')
                {
                    state = 0;
                }
                else
                {
                    state = 0;
                    printf("Error: Missing closing brace.\n");
                    exit(1);
                }
                break;

            case 2:
                if (str[i] == ')')
                {
                    state = 0;
                }
                else
                {
                    state = 0;
                    printf("Error: Missing closing parenthesis.\n");
                    exit(1);
                }
                break;

            case 3:
                if (str[i] == '"')
                {
                    state = 0;
                }
                else
                {
                    state = 0;
                    printf("Error: Missing closing quotation mark.\n");
                    exit(1);
                }
                break;
        }

        i++;
    }

    if (state == 0)
    {
        printf("Syntax accepted.\n");
    }
    else
    {
        printf("Error: Invalid syntax.\n");
        exit(1);
    }

    return 0;
}