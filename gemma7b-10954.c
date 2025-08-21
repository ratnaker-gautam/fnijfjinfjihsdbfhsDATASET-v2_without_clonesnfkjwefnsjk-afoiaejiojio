//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;
    char *r = NULL;

    // Remove leading and trailing spaces
    while (*p && (*p == ' ' || *p == '\t'))
    {
        p++;
    }

    // Normalize case
    while (q = strchr(p, '-'))
    {
        r = strchr(p, '_');
        if (r && r - p > q - p)
        {
            *q = '_';
        }
    }

    // Remove invalid characters
    p = strchr(url, '<');
    if (p)
    {
        while (p)
        {
            *p = '_';
            p = strchr(p, '<');
        }
    }

    // Remove excessive special characters
    p = strchr(url, '&');
    if (p)
    {
        while (p)
        {
            *p = '_';
            p = strchr(p, '&');
        }
    }

    // Trim trailing spaces
    while (*q && *q == ' ')
    {
        q--;
    }

    // Null terminate the string
    *q = '\0';

    // Return the sanitized URL
    return url;
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with special characters and spaces.";

    sanitize_url(url);

    printf("Sanitized URL: %s", url);

    return 0;
}