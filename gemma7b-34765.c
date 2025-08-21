//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 256

int main()
{
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL: ");
    scanf("%s", url);

    // Sanitize the URL
    sanitize_url(url, sanitized_url);

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}

void sanitize_url(char *url, char *sanitized_url)
{
    char *p = url;
    char *q = sanitized_url;

    // Remove leading and trailing spaces
    while (*p == ' ')
    {
        p++;
    }
    while (*p == ' ')
    {
        p--;
    }

    // Remove invalid characters
    while (*p)
    {
        if (*p < 'a' || *p > 'z')
        {
            p++;
        }
        else
        {
            *q++ = *p;
        }
    }

    // Null terminate the sanitized URL
    *q = NULL;
}