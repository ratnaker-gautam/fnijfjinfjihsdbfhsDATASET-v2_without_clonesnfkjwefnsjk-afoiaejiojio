//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i, len, flag = 0;

    printf("Enter a string: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    len = strlen(buffer);

    // Remove leading and trailing whitespaces
    for (i = 0; i < len && isspace(buffer[i]); i++)
    {
        buffer[i] = '\0';
    }

    // Convert all uppercase letters to lowercase
    for (i = 0; i < len; i++)
    {
        if (isupper(buffer[i]))
        {
            buffer[i] = tolower(buffer[i]);
        }
    }

    // Remove punctuation and special characters
    for (i = 0; i < len; i++)
    {
        if (!isalnum(buffer[i]))
        {
            buffer[i] = '\0';
        }
    }

    // Check if the sanitized string is empty
    if (strlen(buffer) == 0)
    {
        printf("The sanitized string is empty.\n");
    }
    else
    {
        printf("The sanitized string is: %s\n", buffer);
    }

    return 0;
}