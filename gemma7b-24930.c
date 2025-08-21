//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: multiplayer
#include <stdio.h>
#include <string.h>

#define MAX_URL_LENGTH 256

void sanitize_url(char *url)
{
    char *p = url;
    char *q = NULL;

    // Remove leading and trailing spaces
    while (*p && isspace(*p))
    {
        p++;
    }

    // Remove invalid characters
    while (*p)
    {
        if (!isalnum(*p) && *p != '.' && *p != '/' && *p != '-')
        {
            q = p;
            *q = '\0';
        }
        else
        {
            p++;
        }
    }

    // Normalize case
    char *u = url;
    while (*u)
    {
        *u = tolower(*u);
        u++;
    }

    // Return the sanitized URL
    return;
}

int main()
{
    char url[MAX_URL_LENGTH] = "invalid_url! with.special characters!123";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}