//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 512

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Remove all non-ASCII characters
    while (*p)
    {
        if (!isalnum(*p) && *p != '-' && *p != '_')
        {
            *q = p;
            *q++ = '\0';
        } else
        {
            *q = p;
            q++;
        }
        p++;
    }

    // Normalize case
    for (p = url; *p; p++)
    {
        *p = tolower(*p);
    }

    // Trim leading and trailing whitespace
    while (*url == ' ')
    {
        url++;
    }
    while (*url != '\0' && *url == ' ')
    {
        url--;
    }

    // Return the sanitized URL
    return;
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with some special characters!?!?!#$%^&*()";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}