//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: automated
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_URL_LEN 255

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Normalize whitespaces
    while (*p)
    {
        if (isspace(*p))
        {
            *p = '_';
        }
        p++;
    }

    // Remove invalid characters
    while (*q)
    {
        if (!isalnum(*q) && *q != '.' && *q != '-')
        {
            *q = '\0';
        }
        q++;
    }

    // Convert uppercase letters to lowercase
    while (*p)
    {
        *p = tolower(*p);
        p++;
    }

    // Trim trailing slashes
    if (url[strlen(url) - 1] == '/')
    {
        url[strlen(url) - 1] = '\0';
    }
}

int main()
{
    char url[MAX_URL_LEN] = "This is a sample URL with spaces, invalid characters, and uppercase letters.";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}