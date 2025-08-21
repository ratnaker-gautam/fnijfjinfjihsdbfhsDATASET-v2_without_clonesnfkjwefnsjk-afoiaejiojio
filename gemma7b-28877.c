//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    char current_key[MAX_BUFFER_SIZE];
    char current_value[MAX_BUFFER_SIZE];
    int json_depth = 0;
    int json_error = 0;
    FILE *fp = fopen("test.json", "r");

    if (fp == NULL)
    {
        json_error = 1;
        printf("Error opening file: test.json\n");
    }

    while (!json_error && fgets(buffer, MAX_BUFFER_SIZE, fp) != NULL)
    {
        for (i = 0; buffer[i] != '\0'; i++)
        {
            switch (buffer[i])
            {
                case '"':
                    if (json_depth == 0)
                    {
                        current_key[0] = '\0';
                        json_depth++;
                    }
                    else
                    {
                        current_value[0] = '\0';
                        json_depth--;
                    }
                    break;
                case ':':
                    if (current_key[0] != '\0')
                    {
                        current_value[0] = '\0';
                        json_depth++;
                    }
                    break;
                case ',':
                    if (current_key[0] != '\0')
                    {
                        current_value[0] = '\0';
                        json_depth++;
                    }
                    break;
                default:
                    if (current_key[0] != '\0' && current_value[0] != '\0')
                    {
                        printf("Error: Unexpected character: %c\n", buffer[i]);
                        json_error = 1;
                    }
                    else if (current_key[0] != '\0')
                    {
                        strcat(current_value, &buffer[i]);
                    }
                    else
                    {
                        strcat(current_key, &buffer[i]);
                    }
                    break;
            }
        }
    }

    fclose(fp);

    if (json_error)
    {
        printf("Error parsing JSON: %s\n", current_key);
    }
    else
    {
        printf("Key: %s, Value: %s\n", current_key, current_value);
    }

    return 0;
}