//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *p = url;
    char *start = NULL;
    char *end = NULL;

    // Remove leading and trailing spaces
    while (*p && isspace(*p))
    {
        p++;
    }

    // Find the start of the URL
    while (*p && !isalnum(*p))
    {
        p++;
    }

    // Find the end of the URL
    while (*p && isalnum(*p))
    {
        end = p;
        p++;
    }

    // If the URL is valid, truncate it and remove special characters
    if (start && end)
    {
        *end = '\0';
        url = strchr(start, '?');
        if (url)
        {
            *url = '\0';
        }
    }

    // Return the sanitized URL
    return;
}

int main()
{
    char url[MAX_URL_LENGTH] = "  foo bar.com?query=param&test=1#anchor";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}