//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *p = url;
    char *start = url;

    // Strip leading and trailing spaces
    while (*p && isspace(*p))
    {
        p++;
    }

    // Remove invalid characters
    while (*p)
    {
        if (!isalnum(*p) && *p != '-' && *p != '_')
        {
            p = strcspn(p, "abcdefghijklmnopqrstupqrABC");
        }
        else
        {
            p++;
        }
    }

    // Remove repeated special characters
    if (start != url)
    {
        char *prev = start;
        while (*p)
        {
            if (*prev == *p && prev != url)
            {
                p = strcspn(p, "abcdefghijklmnopqrstupqrABC");
            }
            else
            {
                prev = p;
                p++;
            }
        }
    }

    // Trim trailing spaces
    while (*p && isspace(*p))
    {
        p--;
    }

    // Null terminate the sanitized URL
    *p = '\0';
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with lots of special characters!$$%^&*()_+-={}[]|\\";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}