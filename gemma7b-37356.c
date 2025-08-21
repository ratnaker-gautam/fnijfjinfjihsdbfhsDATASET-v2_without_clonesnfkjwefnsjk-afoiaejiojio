//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 256

int sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Normalize case
    while (*p)
    {
        *p = tolower(*p);
        p++;
    }

    // Remove invalid characters
    while (*q)
    {
        if (!isalnum(*q) && *q != '-' && *q != '_')
        {
            *q = '\0';
        }
        else
        {
            q++;
        }
    }

    // Remove duplicate consecutive special characters
    char prev = '\0';
    q = url;
    while (*q)
    {
        if (prev == *q && *q != '\0')
        {
            prev = *q;
            *q = '\0';
        }
        else
        {
            prev = *q;
            q++;
        }
    }

    return 0;
}

int main()
{
    char url[MAX_URL_LEN] = "This is a url with special characters!%^&*()";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}