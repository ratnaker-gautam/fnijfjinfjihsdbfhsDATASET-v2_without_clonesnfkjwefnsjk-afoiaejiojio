//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void parse_c_syntax(char *buffer)
{
    int i = 0;
    int state = 0;
    char current_symbol = '\0';

    while (buffer[i] != '\0')
    {
        switch (state)
        {
            case 0:
                if (buffer[i] == '{' || buffer[i] == '(')
                {
                    current_symbol = buffer[i];
                    state = 1;
                }
                else if (buffer[i] == ' ')
                {
                    state = 2;
                }
                else
                {
                    printf("Error: Unexpected symbol.\n");
                    exit(1);
                }
                break;

            case 1:
                if (buffer[i] == '}')
                {
                    state = 0;
                }
                else if (buffer[i] == ')')
                {
                    state = 0;
                }
                else
                {
                    printf("Error: Missing closing parenthesis.\n");
                    exit(1);
                }
                break;

            case 2:
                if (buffer[i] == ' ')
                {
                    state = 0;
                }
                else
                {
                    printf("Error: Unexpected symbol.\n");
                    exit(1);
                }
                break;
        }

        i++;
    }

    if (state == 0)
    {
        printf("Syntax parsed successfully.\n");
    }
    else
    {
        printf("Error: Syntax parsing failed.\n");
        exit(1);
    }
}

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "int main() { printf(\"Hello, world!\"); }";
    parse_c_syntax(buffer);

    return 0;
}