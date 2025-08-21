//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    int i = 0;
    int state = 0;
    char currentKey[MAX_BUFFER_SIZE] = "";
    char currentValue[MAX_BUFFER_SIZE] = "";

    printf("Enter JSON data: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    for (i = 0; buffer[i] != '\0'; i++)
    {
        switch (state)
        {
            case 0:
                // Start of document, look for "{" or "]"
                if (buffer[i] == '{' || buffer[i] == ']')
                {
                    state = 1;
                }
                break;
            case 1:
                // Key-value pair, store key and value
                if (buffer[i] == '"')
                {
                    state = 2;
                }
                else if (buffer[i] == ':')
                {
                    state = 3;
                }
                break;
            case 2:
                // Store key
                memcpy(currentKey, buffer + i, strlen(buffer + i));
                state = 4;
                break;
            case 3:
                // Store value
                memcpy(currentValue, buffer + i, strlen(buffer + i));
                state = 5;
                break;
            case 4:
                // After key, look for colon
                if (buffer[i] == ':')
                {
                    state = 3;
                }
                break;
            case 5:
                // After value, look for comma or closing bracket
                if (buffer[i] == ',')
                {
                    state = 1;
                }
                else if (buffer[i] == '}')
                {
                    state = 6;
                }
                break;
            case 6:
                // End of document, printing data
                printf("Key: %s, Value: %s\n", currentKey, currentValue);
                memset(currentKey, '\0', MAX_BUFFER_SIZE);
                memset(currentValue, '\0', MAX_BUFFER_SIZE);
                state = 0;
                break;
        }
    }

    return 0;
}