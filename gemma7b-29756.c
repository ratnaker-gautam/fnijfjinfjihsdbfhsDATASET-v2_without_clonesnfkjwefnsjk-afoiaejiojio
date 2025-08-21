//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    int i = 0;
    int is_valid = 0;

    printf("Enter a string: ");

    // Loop to read characters until the user enters a newline character
    while (1)
    {
        char character = getchar();

        // Check if the character is a newline character
        if (character == '\n')
        {
            break;
        }

        // Add the character to the buffer
        buffer[i] = character;
        i++;

        // Check if the buffer is full
        if (i == MAX_BUFFER_SIZE - 1)
        {
            printf("Error: buffer full!\n");
            exit(1);
        }
    }

    // Terminate the string with a null character
    buffer[i] = '\0';

    // Check if the string is valid
    is_valid = validate_string(buffer);

    // If the string is valid, print it
    if (is_valid)
    {
        printf("Your string: %s\n", buffer);
    }
    else
    {
        printf("Error: invalid string!\n");
    }

    return 0;
}

int validate_string(char *string)
{
    // Check if the string is too short
    if (strlen(string) < 3)
    {
        return 0;
    }

    // Check if the string contains any special characters
    for (int i = 0; i < strlen(string); i++)
    {
        if (string[i] < 32 || string[i] > 126)
        {
            return 0;
        }
    }

    // Check if the string contains any numbers
    for (int i = 0; i < strlen(string); i++)
    {
        if (string[i] >= '0' && string[i] <= '9')
        {
            return 0;
        }
    }

    // The string is valid
    return 1;
}