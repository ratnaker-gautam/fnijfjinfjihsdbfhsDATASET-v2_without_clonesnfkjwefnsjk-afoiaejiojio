//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 255

void sanitize_url(char *url)
{
    char *p = url;
    char *start = NULL;
    char *end = NULL;

    // Strip leading and trailing spaces
    while (*p && isspace(*p))
    {
        p++;
    }

    // Find the start of the URL
    while (*p && !isalnum(*p) && *p != ':')
    {
        p++;
    }

    // Find the end of the URL
    while (*p && isalnum(*p))
    {
        p++;
    }

    // If the URL is valid, copy it to a new string
    if (start && end)
    {
        *url = malloc((end - start + 1) * sizeof(char));
        memcpy(url, start, end - start);
        url[end - start] = '\0';
    }
    else
    {
        *url = NULL;
    }
}

int main()
{
    char url[MAX_URL_LEN] = "   http://invalid-url.com/foo bar?query=param#fragment";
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