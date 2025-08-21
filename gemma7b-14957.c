//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    size_t buffer_size = 0;

    // Get user input
    printf("Enter a message: ");
    getline(buffer, MAX_BUFFER_SIZE, stdin);

    // Sanitize the input
    buffer_size = sanitize_input(buffer);

    // Print the sanitized input
    printf("Sanitized message: ");
    printf("%.*s", buffer_size, buffer);

    return 0;
}

int sanitize_input(char *buffer)
{
    char *p = buffer;
    size_t size = 0;

    // Remove leading and trailing whitespace
    while (isspace(*p))
    {
        p++;
    }

    // Remove non-ASCII characters
    while (*p)
    {
        if (!isalnum(*p))
        {
            p++;
        }
        else
        {
            size++;
            p++;
        }
    }

    // Return the size of the sanitized input
    return size;
}