//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: funny
#include <stdio.h>
#include <string.h>

#define MAX_URL_LENGTH 256

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample url with lots of crazy characters!@#$%^&*()_+-={}[]|\\:;`~";
    char sanitized_url[MAX_URL_LENGTH];

    // Step 1: Remove all special characters
    char* ptr = url;
    char* sanitized_ptr = sanitized_url;
    while (*ptr)
    {
        if (*ptr >= 'a' && *ptr <= 'z')
        {
            *sanitized_ptr = *ptr;
            sanitized_ptr++;
        }
        else if (*ptr >= 'A' && *ptr <= 'Z')
        {
            *sanitized_ptr = *ptr;
            sanitized_ptr++;
        }
        else if (*ptr >= '0' && *ptr <= '9')
        {
            *sanitized_ptr = *ptr;
            sanitized_ptr++;
        }
        else if (*ptr == '_')
        {
            *sanitized_ptr = '-';
            sanitized_ptr++;
        }
        else if (*ptr == '-')
        {
            *sanitized_ptr = '_';
            sanitized_ptr++;
        }
        else if (*ptr == '.')
        {
            *sanitized_ptr = '-';
            sanitized_ptr++;
        }
        ptr++;
    }

    // Step 2: Trim trailing whitespace
    while (sanitized_url[strlen(sanitized_url) - 1] == ' ')
    {
        sanitized_url[strlen(sanitized_url) - 1] = '\0';
    }

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}