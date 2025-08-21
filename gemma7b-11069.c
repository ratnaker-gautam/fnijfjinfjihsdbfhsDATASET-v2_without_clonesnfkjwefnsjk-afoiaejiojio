//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    memset(buffer, 0, MAX_BUFFER_SIZE);

    printf("Enter a hexadecimal number: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Paranoid checks to ensure the input is valid
    if (strlen(buffer) > 64)
    {
        printf("Error: Input too long.\n");
        exit(1);
    }

    // Check for non-hex characters
    for (int i = 0; i < strlen(buffer); i++)
    {
        if (!((buffer[i] >= 'a' && buffer[i] <= 'f') || (buffer[i] >= 'A' && buffer[i] <= 'F') || (buffer[i] >= '0' && buffer[i] <= '9')))
        {
            printf("Error: Invalid characters.\n");
            exit(1);
        }
    }

    // Convert the input to uppercase and remove leading zeros
    char converted_buffer[MAX_BUFFER_SIZE];
    memset(converted_buffer, 0, MAX_BUFFER_SIZE);
    int converted_index = 0;
    int index = 0;

    for (int i = 0; i < strlen(buffer); i++)
    {
        if (buffer[i] >= 'a' && buffer[i] <= 'f')
        {
            converted_buffer[converted_index] = buffer[i] - 32;
            converted_index++;
        }
        else if (buffer[i] >= 'A' && buffer[i] <= 'F')
        {
            converted_buffer[converted_index] = buffer[i] - 32;
            converted_index++;
        }
        else if (buffer[i] >= '0' && buffer[i] <= '9')
        {
            if (index == 0)
            {
                converted_buffer[converted_index] = buffer[i] - 48;
                converted_index++;
            }
            else
            {
                printf("Error: Invalid format.\n");
                exit(1);
            }
        }
        index++;
    }

    // Convert the converted number to an integer
    int number = strtol(converted_buffer, NULL, 16);

    // Print the converted number
    printf("Converted number: %d\n", number);

    return 0;
}