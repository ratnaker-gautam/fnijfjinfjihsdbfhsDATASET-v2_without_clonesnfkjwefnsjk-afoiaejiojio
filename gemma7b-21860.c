//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: shocked
#include <stdio.h>
#include <string.h>

void sanitize_input(char *input)
{
    // Remove all vowels from the input
    char *p = input;
    while (*p)
    {
        if (*p >= 'a' && *p <= 'z')
        {
            *p = ' ';
        }
        p++;
    }

    // Remove all numbers from the input
    p = input;
    while (*p)
    {
        if (*p >= '0' && *p <= '9')
        {
            *p = ' ';
        }
        p++;
    }

    // Remove all special characters from the input
    p = input;
    while (*p)
    {
        if (*p >= '!' && *p <= '~')
        {
            *p = ' ';
        }
        p++;
    }

    // Normalize the input
    input = strcspn(input, " ");
    return;
}

int main()
{
    char input[1024];

    printf("Enter a message: ");
    fgets(input, 1024, stdin);

    sanitize_input(input);

    printf("Your sanitized message is: %s\n", input);

    return 0;
}