//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: active
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_URL_LENGTH 256

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;
    char *r = url;

    // Remove all non-alphanumeric characters
    while (*p)
    {
        if (!isalnum(*p))
        {
            *q = p;
            *r = NULL;
        }
        else
        {
            *q = p;
            r = q;
        }
        p++;
    }

    // Normalize case and remove trailing slashes
    if (r)
    {
        *r = tolower(*r);
        while (r && *r == '/')
        {
            *r = NULL;
            r--;
        }
    }

    // Trim leading and trailing spaces
    while (url && isspace(*url))
    {
        url++;
    }

    while (url && isspace(*url))
    {
        url--;
    }

    // Return the sanitized URL
    return;
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with non-alphanumeric characters, spaces, and trailing slashes.";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}