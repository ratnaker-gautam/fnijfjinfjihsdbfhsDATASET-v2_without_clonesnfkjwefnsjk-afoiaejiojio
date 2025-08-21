//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_c_syntax(char *source_code)
{
    int i = 0;
    int state = 0;
    char current_token[256] = "";

    // States:
    // 0 - Start
    // 1 - Identifier
    // 2 - Number
    // 3 - Operator
    // 4 - Parentheses

    while (source_code[i] != '\0')
    {
        switch (state)
        {
            case 0:
                if (source_code[i] == 'a' - 'A' || source_code[i] == 'a' - 'a')
                {
                    state = 1;
                    current_token[0] = source_code[i];
                }
                else if (source_code[i] >= '0' && source_code[i] <= '9')
                {
                    state = 2;
                    current_token[0] = source_code[i];
                }
                else if (source_code[i] == '+')
                {
                    state = 3;
                    current_token[0] = source_code[i];
                }
                else if (source_code[i] == '(')
                {
                    state = 4;
                    current_token[0] = source_code[i];
                }
                break;

            case 1:
                if (source_code[i] >= 'a' && source_code[i] <= 'z')
                {
                    current_token[i - 1] = source_code[i];
                }
                else
                {
                    state = 0;
                }
                break;

            case 2:
                if (source_code[i] >= '0' && source_code[i] <= '9')
                {
                    current_token[i - 1] = source_code[i];
                }
                else
                {
                    state = 0;
                }
                break;

            case 3:
                if (source_code[i] == '+')
                {
                    current_token[0] = source_code[i];
                }
                else
                {
                    state = 0;
                }
                break;

            case 4:
                if (source_code[i] == ')')
                {
                    current_token[0] = source_code[i];
                    state = 0;
                }
                else
                {
                    state = 0;
                }
                break;
        }

        i++;
    }

    printf("Tokens:\n");
    for (i = 0; current_token[i] != '\0'; i++)
    {
        printf("%s ", current_token[i]);
    }
}

int main()
{
    parse_c_syntax("int main() { return 0; }");

    return 0;
}