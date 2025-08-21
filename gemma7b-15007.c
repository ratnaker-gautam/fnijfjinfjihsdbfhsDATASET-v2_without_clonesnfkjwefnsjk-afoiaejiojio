//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    int is_valid = 0;

    printf("Enter a string: ");

    // Get the user input
    while (1)
    {
        char ch = getchar();

        // Check if the user has entered the end of the line
        if (ch == '\n')
        {
            break;
        }

        // Check if the character is alphanumeric
        if (isalnum(ch))
        {
            // Add the character to the buffer
            buffer[i++] = ch;
        }
    }

    // Null terminate the buffer
    buffer[i] = '\0';

    // Check if the input is valid
    if (strlen(buffer) > 0)
    {
        is_valid = 1;
    }

    // Print the sanitized input
    if (is_valid)
    {
        printf("Sanitized input: %s\n", buffer);
    }
    else
    {
        printf("Invalid input.\n");
    }

    return 0;
}