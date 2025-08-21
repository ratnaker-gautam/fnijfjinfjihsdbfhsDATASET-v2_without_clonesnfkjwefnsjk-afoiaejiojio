//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char *start, *end, *current;
    int state = 0;

    printf("Enter C syntax: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    start = buffer;
    end = buffer + strlen(buffer) - 1;
    current = start;

    while (current <= end)
    {
        switch (state)
        {
            case 0:
                if (*current == '{' || *current == '[')
                {
                    state = 1;
                    current++;
                }
                else if (*current == ')')
                {
                    state = 2;
                    current++;
                }
                else if (*current == '}')
                {
                    state = 3;
                    current++;
                }
                else
                {
                    printf("Syntax error!\n");
                    return 1;
                }
            case 1:
                if (*current == '}')
                {
                    state = 0;
                    current++;
                }
                else
                {
                    current++;
                }
            case 2:
                if (*current == '[')
                {
                    state = 1;
                    current++;
                }
                else
                {
                    current++;
                }
            case 3:
                if (*current == '{')
                {
                    state = 1;
                    current++;
                }
                else
                {
                    current++;
                }
            default:
                break;
        }
    }

    if (state == 0)
    {
        printf("Syntax OK!\n");
    }
    else
    {
        printf("Syntax error!\n");
    }

    return 0;
}