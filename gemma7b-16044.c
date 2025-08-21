//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: careful
#include <stdio.h>
#include <stdlib.h>

void parse_c_syntax(char *source)
{
    int i = 0;
    char current_token[1024] = "";
    char previous_token[1024] = "";
    int state = 0; // 0 - normal, 1 - in parenthesis, 2 - in square brackets

    while (source[i] != '\0')
    {
        switch (source[i])
        {
            case '(':
                strcpy(previous_token, current_token);
                strcpy(current_token, "(");
                state = 1;
                break;
            case ')':
                strcpy(previous_token, current_token);
                strcpy(current_token, ")");
                state = 0;
                break;
            case '[':
                strcpy(previous_token, current_token);
                strcpy(current_token, "[");
                state = 2;
                break;
            case ']':
                strcpy(previous_token, current_token);
                strcpy(current_token, "]");
                state = 0;
                break;
            default:
                strcat(current_token, &source[i]);
                break;
        }

        i++;
    }

    printf("Previous token: %s\n", previous_token);
    printf("Current token: %s\n", current_token);
    printf("State: %d\n", state);
}

int main()
{
    char source[] = "int main() { return 0; }";
    parse_c_syntax(source);

    return 0;
}