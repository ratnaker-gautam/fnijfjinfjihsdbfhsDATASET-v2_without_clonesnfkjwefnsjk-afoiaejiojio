//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i, j, k, l, state = 0, nested = 0, depth = 0;
    char current_key[MAX_BUFFER_SIZE], current_value[MAX_BUFFER_SIZE];

    printf("Enter JSON data: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    for (i = 0; buffer[i] != '\0'; i++)
    {
        switch (state)
        {
            case 0:
                if (buffer[i] == '"')
                {
                    state = 1;
                }
                break;

            case 1:
                if (buffer[i] == '"')
                {
                    state = 2;
                }
                else
                {
                    strcpy(current_key, buffer + i);
                }
                break;

            case 2:
                if (buffer[i] == ':')
                {
                    state = 3;
                }
                else
                {
                    strcpy(current_value, buffer + i);
                }
                break;

            case 3:
                if (buffer[i] == '}')
                {
                    state = 0;
                }
                else if (buffer[i] == '[')
                {
                    nested++;
                    state = 4;
                }
                else
                {
                    printf("Error: Unexpected character.\n");
                    exit(1);
                }
                break;

            case 4:
                if (buffer[i] == ']')
                {
                    nested--;
                    state = 0;
                }
                else
                {
                    printf("Error: Unexpected character.\n");
                    exit(1);
                }
                break;
        }

        depth++;
    }

    printf("JSON data parsed:\n");
    printf("Key: %s, Value: %s\n", current_key, current_value);

    return 0;
}