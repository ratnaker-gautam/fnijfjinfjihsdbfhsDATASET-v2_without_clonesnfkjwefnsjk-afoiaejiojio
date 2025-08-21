//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;
    char ch;

    // Normalize the URL by converting all uppercase letters to lowercase
    while (*p)
    {
        *p = tolower(*p);
        p++;
    }

    // Remove all special characters except alphanumeric characters, underscores, and hyphens
    while (*q)
    {
        ch = *q;
        if (!isalnum(ch) && ch != '_' && ch != '-')
        {
            *q = '\0';
        }
        else
        {
            q++;
        }
    }

    // Remove consecutive duplicates of alphanumeric characters
    p = url;
    while (*p)
    {
        int count = 1;
        char prev = *p;
        while (*q && *q == prev)
        {
            q++;
            count++;
        }
        if (count > 1)
        {
            sprintf(url, "%s%c", p, count - 1);
            p += count - 1;
        }
        else
        {
            p++;
        }
    }

    // Ensure the URL length is within the allowed limit
    if (strlen(url) > MAX_URL_LENGTH)
    {
        url[MAX_URL_LENGTH - 1] = '\0';
    }
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with many special characters and repeated words.";

    sanitize_url(url);

    printf("Sanitized URL: %s", url);

    return 0;
}