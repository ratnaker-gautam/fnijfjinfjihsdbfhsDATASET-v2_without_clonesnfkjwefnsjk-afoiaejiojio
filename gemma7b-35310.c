//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: modular
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Remove leading and trailing spaces
    while (*p == ' ')
    {
        p++;
    }
    while (*q && *q != ' ')
    {
        q++;
    }

    // Normalize case
    for (p = q; *p; p++)
    {
        *p = tolower(*p);
    }

    // Remove special characters
    for (p = q; *p; p++)
    {
        if (!isalnum(*p) && *p != '-' && *p != '_')
        {
            *p = '_';
        }
    }

    // Trim trailing _
    if (q[-1] == '_')
    {
        q--;
    }

    // Copy sanitized URL to original buffer
    strncpy(url, q, MAX_URL_LENGTH);
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with special characters!^&*()";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}