//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: artistic
#include <stdio.h>
#include <string.h>

void parse_syntax(char *code)
{
    int i = 0;
    char token[20];

    while (code[i] != '\0')
    {
        char c = code[i];

        if (c == '{' || c == '}' || c == '(' || c == ')')
        {
            token[0] = c;
            token[1] = '\0';
            printf("Found token: %s\n", token);
        }
        else if (c >= 'a' && c <= 'z')
        {
            token[0] = c;
            token[1] = '\0';
            printf("Found token: %s\n", token);
        }
        else if (c == '+')
        {
            token[0] = '+';
            token[1] = '\0';
            printf("Found token: %s\n", token);
        }
        else if (c == '-')
        {
            token[0] = '-';
            token[1] = '\0';
            printf("Found token: %s\n", token);
        }
        else if (c == '*')
        {
            token[0] = '*';
            token[1] = '\0';
            printf("Found token: %s\n", token);
        }
        else if (c == '/')
        {
            token[0] = '/';
            token[1] = '\0';
            printf("Found token: %s\n", token);
        }

        i++;
    }
}

int main()
{
    char code[] = "int main() { printf(\"Hello, world!\"); }";

    parse_syntax(code);

    return 0;
}