//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    int state = 0;
    char current_token[MAX_BUFFER_SIZE] = "";

    printf("Enter a C syntax expression: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    for (i = 0; buffer[i] != '\0'; i++)
    {
        switch (state)
        {
            case 0:
                if (buffer[i] == '{' || buffer[i] == '(')
                {
                    state = 1;
                    current_token[0] = buffer[i];
                }
                else if (buffer[i] == '"')
                {
                    state = 2;
                    current_token[0] = '"';
                }
                else
                {
                    current_token[i] = buffer[i];
                }
                break;
            case 1:
                if (buffer[i] == '}')
                {
                    state = 0;
                    printf("Token: %s\n", current_token);
                }
                else
                {
                    current_token[i] = buffer[i];
                }
                break;
            case 2:
                if (buffer[i] == '"')
                {
                    state = 0;
                    printf("Token: %s\n", current_token);
                }
                else
                {
                    current_token[i] = buffer[i];
                }
                break;
        }
    }

    return 0;
}