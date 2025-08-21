//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 256

void sanitize_url(char *url)
{
    char *p = url;
    char *start = NULL;
    int i = 0;

    // Iterate over the URL to find the start of the actual path
    while (*p)
    {
        if (isalnum(*p) || *p == '_')
        {
            if (!start)
            {
                start = p;
            }
        }
        p++;
    }

    // If there is no valid path, return
    if (!start)
    {
        return;
    }

    // Remove all non-alphanumeric characters
    p = start;
    while (*p)
    {
        if (!isalnum(*p))
        {
            *p = '_';
        }
        p++;
    }

    // Normalize the path by converting all uppercase letters to lowercase
    p = start;
    while (*p)
    {
        *p = tolower(*p);
        p++;
    }

    // Return the sanitized URL
    strcpy(url, start);
}

int main()
{
    char url[MAX_URL_LEN] = "http://example.com/foo/bar?query=test&param=123";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}