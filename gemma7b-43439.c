//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: multiplayer
#include <stdio.h>
#include <string.h>

#define MAX_URL_LENGTH 256

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Strip leading and trailing spaces
    while (*p && isspace(*p))
    {
        p++;
    }

    // Remove invalid characters
    while (*q)
    {
        if (!isalnum(*q) && *q != '-' && *q != '_')
        {
            q = strcspn(q, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_");
        } else
        {
            q++;
        }
    }

    // Normalize case
    char *r = url;
    while (*r)
    {
        *r = tolower(*r);
        r++;
    }

    // Lengthen the URL if necessary
    if (strlen(url) > MAX_URL_LENGTH)
    {
        url = realloc(url, MAX_URL_LENGTH);
    }

    // Null-terminate the URL
    url[MAX_URL_LENGTH - 1] = '\0';
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with invalid characters, spaces, and case sensitivity";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}