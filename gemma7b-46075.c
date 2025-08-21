//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LEN 255

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;
    int flag = 0;

    // Remove leading and trailing spaces
    while (*p == ' ')
    {
        p++;
    }

    // Replace all consecutive spaces with '+'
    while (*p && *q && (*p - *q) == 1)
    {
        q = p;
        p++;
        *q = '+';
    }

    // Remove invalid characters
    for (p = url; *p; p++)
    {
        if (*p < 'a' || *p > 'z')
        {
            *p = '_';
        }
    }

    // Normalize case
    for (p = url; *p; p++)
    {
        if (*p >= 'A' && *p <= 'Z')
        {
            *p = *p - 32;
        }
    }

    // Check if the URL is too long
    if (strlen(url) >= MAX_URL_LEN)
    {
        url = NULL;
    }

    return;
}

int main()
{
    char url[MAX_URL_LEN] = "This is a sample URL with spaces and special characters!";

    sanitize_url(url);

    if (url)
    {
        printf("Sanitized URL: %s\n", url);
    }
    else
    {
        printf("Error sanitizing URL.\n");
    }

    return 0;
}