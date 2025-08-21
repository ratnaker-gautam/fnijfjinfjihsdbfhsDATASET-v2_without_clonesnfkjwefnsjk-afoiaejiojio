//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void sanitize_user_input(char *input)
{
    // Remove all vowels from the input
    char *p = input;
    while (*p)
    {
        if (*p >= 'a' && *p <= 'z')
        {
            *p = '_';
        }
        p++;
    }

    // Replace all exclamation marks with a question mark
    p = input;
    while (*p)
    {
        if (*p == '!')
        {
            *p = '?';
        }
        p++;
    }

    // Convert all numbers to asterisks
    p = input;
    while (*p)
    {
        if (*p >= '0' && *p <= '9')
        {
            *p = '*';
        }
        p++;
    }

    // Remove all punctuation marks
    p = input;
    while (*p)
    {
        if (*p >= '!' && *p <= '/')
        {
            *p = '_';
        }
        p++;
    }

    // Lowercase the remaining characters
    p = input;
    while (*p)
    {
        *p = tolower(*p);
        p++;
    }
}

int main()
{
    char input[1024];

    printf("Enter a message: ");
    fgets(input, 1024, stdin);

    sanitize_user_input(input);

    printf("Sanitized message: %s\n", input);

    return 0;
}