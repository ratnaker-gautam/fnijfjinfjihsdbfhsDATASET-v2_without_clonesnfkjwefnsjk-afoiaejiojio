//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void sanitize_url(char *url)
{
    char *p = url;
    char *start = NULL;
    char *end = NULL;

    // Remove all leading and trailing spaces
    while (*p && (*p == ' ' || *p == '\t'))
    {
        p++;
    }

    // Find the start of the actual URL
    while (*p && *p != '/')
    {
        p++;
    }

    // Find the end of the URL
    end = strchr(p, '?');
    if (end)
    {
        end = NULL;
    }

    // Remove all invalid characters
    while (*p && (*p < 'a' || *p > 'z') && (*p < 'A' || *p > 'Z') && (*p < '0' || *p > '9') && *p != '_')
    {
        p++;
    }

    // Copy the sanitized URL to the original buffer
    if (start)
    {
        memcpy(url, start, end - start);
    }

    // Null-terminate the sanitized URL
    url[end - start] = '\0';
}

int main()
{
    char url[MAX_BUFFER_SIZE] = "  abc/xyz?a=b&c=d  ";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}