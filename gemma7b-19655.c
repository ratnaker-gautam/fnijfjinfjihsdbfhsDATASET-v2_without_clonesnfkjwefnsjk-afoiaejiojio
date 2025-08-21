//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    int i = 0;
    char current_state = 'a';

    printf("Enter JSON data: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    for (i = 0; buffer[i] != '\0'; i++)
    {
        switch (current_state)
        {
            case 'a':
                if (buffer[i] == '"')
                {
                    current_state = 'b';
                }
                else if (buffer[i] == '{')
                {
                    current_state = 'c';
                }
                else if (buffer[i] == '[')
                {
                    current_state = 'd';
                }
                else
                {
                    printf("Error: Invalid JSON syntax.\n");
                    return 1;
                }
                break;
            case 'b':
                if (buffer[i] == '"')
                {
                    current_state = 'a';
                }
                else
                {
                    printf("Error: Invalid JSON syntax.\n");
                    return 1;
                }
                break;
            case 'c':
                if (buffer[i] == '}')
                {
                    current_state = 'a';
                }
                else
                {
                    printf("Error: Invalid JSON syntax.\n");
                    return 1;
                }
                break;
            case 'd':
                if (buffer[i] == ']')
                {
                    current_state = 'a';
                }
                else
                {
                    printf("Error: Invalid JSON syntax.\n");
                    return 1;
                }
                break;
            default:
                printf("Error: Invalid JSON syntax.\n");
                return 1;
        }
    }

    printf("JSON data parsed successfully.\n");

    return 0;
}