//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void parse_syntax(char **buffer)
{
    int i = 0;
    int state = 0;
    char current_symbol = '\0';

    while (buffer[i] != '\0')
    {
        switch (state)
        {
            case 0:
                if (buffer[i] == '{' || buffer[i] == '(' || buffer[i] == '[')
                {
                    current_symbol = buffer[i];
                    state = 1;
                }
                else if (buffer[i] == ')')
                {
                    printf("Syntax error: unmatched parenthesis.\n");
                    exit(1);
                }
                break;

            case 1:
                if (buffer[i] == '}')
                {
                    if (current_symbol == '{')
                    {
                        state = 0;
                    }
                    else
                    {
                        printf("Syntax error: unmatched braces.\n");
                        exit(1);
                    }
                }
                else if (buffer[i] == ')')
                {
                    printf("Syntax error: unmatched parenthesis.\n");
                    exit(1);
                }
                break;

            case 2:
                if (buffer[i] == '}')
                {
                    state = 0;
                }
                else if (buffer[i] == ')')
                {
                    printf("Syntax error: unmatched parenthesis.\n");
                    exit(1);
                }
                break;
        }

        i++;
    }

    if (state == 0)
    {
        printf("Syntax error: incomplete statement.\n");
        exit(1);
    }

    printf("Syntax parsed successfully.\n");
}

int main()
{
    char buffer[MAX_BUFFER_SIZE];

    printf("Enter a C syntax statement: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    parse_syntax(buffer);

    return 0;
}