//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: creative
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

void parse_c_syntax(char* buffer)
{
    int i = 0;
    int state = 0;
    char current_symbol = '\0';

    for (i = 0; buffer[i] != '\0'; i++)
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
                    printf("Syntax error: unbalanced parenthesis.\n");
                    return;
                }
                break;

            case 1:
                if (buffer[i] == '}')
                {
                    current_symbol = buffer[i];
                    state = 0;
                }
                else if (buffer[i] == ')')
                {
                    printf("Syntax error: unbalanced parenthesis.\n");
                    return;
                }
                break;
        }
    }

    if (state == 1)
    {
        printf("Syntax error: unbalanced parenthesis.\n");
        return;
    }

    printf("Syntax parsed successfully.\n");
}

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "int main() { printf(\"Hello, world!\"); }";
    parse_c_syntax(buffer);

    return 0;
}