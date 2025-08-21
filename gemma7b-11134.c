//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *p = url;
    char *start = url;
    char *end = url + MAX_URL_LENGTH;

    // Remove leading and trailing spaces
    while (p < end && *p == ' ')
    {
        p++;
    }

    // Convert invalid characters to underscores
    while (p < end)
    {
        if (!isalnum(*p))
        {
            *p = '_';
        }
        p++;
    }

    // Normalize case
    char *q = start;
    while (p - start)
    {
        *q = tolower(*p);
        p++;
        q++;
    }

    // Remove duplicate underscores
    p = start;
    q = start;
    while (p < end)
    {
        int count = 0;
        while (q < end && *q == *p)
        {
            count++;
            q++;
        }

        if (count > 1)
        {
            *p = '_';
        }
        else
        {
            p++;
        }
    }

    // Null terminate the sanitized URL
    *p = '\0';
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with invalid characters and spaces.";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}