//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i, j, k, length = 0, state = 0;
    char currentKey[MAX_BUFFER_SIZE];
    char currentValue[MAX_BUFFER_SIZE];

    printf("Enter JSON data: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    for (i = 0; buffer[i] != '\0'; i++)
    {
        switch (state)
        {
            case 0:
                if (buffer[i] == '{')
                {
                    state = 1;
                    currentKey[length] = '\0';
                    currentValue[length] = '\0';
                    length++;
                }
                break;
            case 1:
                if (buffer[i] == '"')
                {
                    state = 2;
                    currentKey[length] = buffer[i];
                    length++;
                }
                break;
            case 2:
                if (buffer[i] == ':')
                {
                    state = 3;
                    currentKey[length] = '\0';
                    currentValue[length] = '\0';
                    length++;
                }
                break;
            case 3:
                if (buffer[i] == ',')
                {
                    state = 0;
                    currentValue[length] = '\0';
                    length++;
                }
                else if (buffer[i] == '}')
                {
                    state = 0;
                    printf("JSON data parsed:\n");
                    for (j = 0; currentKey[j] != '\0'; j++)
                    {
                        printf("%s: %s\n", currentKey[j], currentValue[j]);
                    }
                }
                else
                {
                    currentValue[length] = buffer[i];
                    length++;
                }
                break;
        }
    }

    return 0;
}