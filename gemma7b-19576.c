//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: ultraprecise
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_URL_LENGTH 2048

char sanitize_url(char *url)
{
    char *p = url;
    char *start = url;
    char *end = url + MAX_URL_LENGTH;

    // Normalize spaces
    while (p < end && *p != '\0')
    {
        if (isspace(*p))
        {
            *p = '_';
        }
        p++;
    }

    // Remove invalid characters
    p = start;
    while (p < end && *p != '\0')
    {
        if (!isalnum(*p) && *p != '-' && *p != '_')
        {
            *p = '\0';
        }
        p++;
    }

    // Remove duplicate consecutive underscores
    p = start;
    char prev = '\0';
    while (p < end && *p != '\0')
    {
        if (*p == '_' && prev == '_')
        {
            *p = '\0';
        }
        prev = *p;
        p++;
    }

    return url;
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with lots of special characters! $%^&*()_+-={}[]|\\";
    sanitize_url(url);
    printf("Sanitized URL: %s\n", url);

    return 0;
}