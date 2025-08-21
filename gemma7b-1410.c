//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: standalone
#include <stdio.h>
#include <ctype.h>
#include <string.h>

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
    while (*q != '\0' && *q != ' ')
    {
        q++;
    }
    *q = '\0';

    // Normalize case
    p = url;
    while (*p)
    {
        *p = tolower(*p);
        p++;
    }

    // Remove invalid characters
    p = url;
    while (*p)
    {
        if (!isalnum(*p) && *p != '-' && *p != '_')
        {
            *p = '\0';
        }
        p++;
    }

    // Shorten unnecessary long URLs
    if (strlen(url) > MAX_URL_LENGTH)
    {
        char *new_url = malloc(MAX_URL_LENGTH);
        snprintf(new_url, MAX_URL_LENGTH, "%s...", url);
        strcpy(url, new_url);
    }
}

int main()
{
    char url[MAX_URL_LENGTH] = "  abc-123!@#$%^&*()_+-..com  ";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}