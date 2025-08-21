//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *p = url;
    char *start = NULL;
    char *end = NULL;

    // Strip leading and trailing spaces
    while (*p && (*p == ' ' || *p == '\t'))
    {
        p++;
    }

    // Find the start of the URL
    while (*p && (*p != '/' && *p != '\\'))
    {
        p++;
    }

    // Find the end of the URL
    end = strchr(p, '?');
    if (end)
    {
        end = strchr(p, '#');
        if (end)
        {
            end = NULL;
        }
    }

    // Remove invalid characters
    if (start)
    {
        while (*p && (*p != '/' && *p != '\\' && *p != '*' && *p != '"'))
        {
            p++;
        }
    }

    // Copy the sanitized URL
    if (start)
    {
        int len = end - start + 1;
        memcpy(url, start, len);
        url[len] = '\0';
    }
}

int main()
{
    char url[MAX_URL_LENGTH] = "  /home/user/my-site.com?query=param#anchor";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}