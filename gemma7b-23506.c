//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    char sanitized_buffer[MAX_BUFFER_SIZE] = "";
    int index = 0;
    int ch;

    printf("Enter a string: ");

    // Get the user input
    while ((ch = getchar()) != '\n')
    {
        // Check if the character is valid
        if (isalnum(ch) || ch == ' ')
        {
            // Add the character to the buffer
            buffer[index++] = ch;
        }
    }

    // Terminate the buffer
    buffer[index] = '\0';

    // Sanitize the input
    index = 0;
    while (buffer[index] != '\0')
    {
        // Convert the character to lowercase
        sanitized_buffer[index++] = tolower(buffer[index]);

        // Remove all consecutive spaces
        if (buffer[index] == ' ' && sanitized_buffer[index - 1] == ' ')
        {
            buffer[index] = '\0';
        }
    }

    // Terminate the sanitized buffer
    sanitized_buffer[index] = '\0';

    // Print the sanitized string
    printf("Sanitized string: %s", sanitized_buffer);

    return 0;
}