//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 256

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Remove leading and trailing spaces
    while (isspace(*p))
    {
        p++;
    }
    while (isspace(*q))
    {
        q--;
    }

    // Normalize case
    for (p = q; *p; p++)
    {
        *p = tolower(*p);
    }

    // Remove invalid characters
    for (p = q; *p; p++)
    {
        if (!isalnum(*p) && *p != '-' && *p != '_')
        {
            *p = '\0';
        }
    }

    // Remove duplicate consecutive slashes
    while (q < p && *(q + 1) == '/' && *q == '/')
    {
        q++;
    }

    // Return sanitized URL
    return;
}

int main()
{
    char url[MAX_URL_LEN] = "This is a sample URL with some invalid characters and spaces.";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}