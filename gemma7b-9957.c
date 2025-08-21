//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void sanitize_input(char *buffer)
{
    char *p = buffer;
    char *q = buffer;

    // Strip leading and trailing whitespace
    while (*p == ' ' || *p == '\t' || *p == '\n')
    {
        p++;
    }

    // Normalize spaces
    while (*q)
    {
        if (*q == ' ')
        {
            *q = '\0';
            q++;
        }
        else
        {
            q++;
        }
    }

    // Remove special characters
    for (p = buffer; *p; p++)
    {
        if (*p < 32 || *p > 126)
        {
            *p = '\0';
        }
    }

    // Trim excess whitespace
    p = buffer;
    q = buffer;
    while (*q)
    {
        if (*q == ' ' && *(q - 1) == ' ')
        {
            *q = '\0';
            q--;
        }
        else
        {
            q++;
        }
    }
}

int main()
{
    char buffer[MAX_BUFFER_SIZE];

    printf("Enter a string: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    sanitize_input(buffer);

    printf("Sanitized string: %s", buffer);

    return 0;
}