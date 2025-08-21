//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Remove leading and trailing spaces
    while (*p && isspace(*p))
    {
        p++;
    }
    while (*q && isspace(*q))
    {
        q--;
    }

    // Convert uppercase letters to lowercase
    for (p = q; *p; p++)
    {
        *p = tolower(*p);
    }

    // Normalize special characters
    for (p = q; *p; p++)
    {
        if (*p == '\\' || *p == '/' || *p == '"')
        {
            *p = '_';
        }
    }

    // Trim trailing punctuation
    while (*q && !isalnum(*q))
    {
        q--;
    }

    // Null-terminate the sanitized URL
    *q = '\0';
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with some special characters and spaces.";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}