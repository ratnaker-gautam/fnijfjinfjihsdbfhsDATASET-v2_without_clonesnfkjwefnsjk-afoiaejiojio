//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char sanitized_buffer[MAX_BUFFER_SIZE];
    int i, j, len;

    printf("Enter a URL: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Strip all non-alphanumeric characters
    len = 0;
    for (i = 0; buffer[i] != '\0'; i++)
    {
        if (isalnum(buffer[i]))
        {
            sanitized_buffer[len++] = buffer[i];
        }
    }

    // Replace all occurrences of "www." with "w."
    for (i = 0; sanitized_buffer[i] != '\0'; i++)
    {
        if (strcmp(sanitized_buffer + i, "www.") == 0)
        {
            strcpy(sanitized_buffer + i, "w.");
            len--;
        }
    }

    // Remove all duplicate characters
    j = 0;
    for (i = 0; sanitized_buffer[i] != '\0'; i++)
    {
        int flag = 0;
        for (int k = 0; k < j; k++)
        {
            if (sanitized_buffer[i] == sanitized_buffer[k])
            {
                flag = 1;
            }
        }
        if (!flag)
        {
            sanitized_buffer[j++] = sanitized_buffer[i];
        }
    }

    // Convert all uppercase letters to lowercase
    for (i = 0; sanitized_buffer[i] != '\0'; i++)
    {
        sanitized_buffer[i] = tolower(sanitized_buffer[i]);
    }

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_buffer);

    return 0;
}