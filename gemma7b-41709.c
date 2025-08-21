//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

void sanitize_user_input(char *buffer)
{
    char *p = buffer;
    char *end = buffer + MAX_BUFFER_SIZE;

    // Remove leading and trailing whitespace
    while (p < end && *p == ' ')
    {
        ++p;
    }

    // Remove consecutive repeated characters
    char prev = '\0';
    while (p < end)
    {
        if (*p == prev && *p != ' ')
        {
            *p = ' ';
        } else
        {
            prev = *p;
        }
        ++p;
    }

    // Normalize case
    char *up = buffer;
    while (p < end)
    {
        *up = toupper(*p);
        ++up;
        ++p;
    }

    // Return sanitized input
    return;
}

int main()
{
    char buffer[MAX_BUFFER_SIZE];

    // Get user input
    printf("Enter a message: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Sanitize user input
    sanitize_user_input(buffer);

    // Print sanitized input
    printf("Sanitized message: %s", buffer);

    return 0;
}