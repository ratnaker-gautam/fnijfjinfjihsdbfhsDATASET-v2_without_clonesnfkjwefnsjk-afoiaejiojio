//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: accurate
#include <stdio.h>
#include <string.h>

#define MAX_LEN 1024

void sanitize_user_input(char *input)
{
    char *ptr = input;
    char *start = input;

    // Remove leading and trailing whitespace
    while (*ptr && isspace(*ptr))
    {
        ptr++;
    }

    // Remove unnecessary characters
    while (*ptr && !isalnum(*ptr))
    {
        ptr++;
    }

    // Normalize case
    ptr = start;
    while (*ptr)
    {
        *ptr = tolower(*ptr);
        ptr++;
    }

    // Limit length
    if (strlen(input) > MAX_LEN)
    {
        input[MAX_LEN - 1] = '\0';
    }
}

int main()
{
    char input[MAX_LEN] = "";

    printf("Enter a string: ");
    fgets(input, MAX_LEN, stdin);

    sanitize_user_input(input);

    printf("Sanitized string: %s\n", input);

    return 0;
}