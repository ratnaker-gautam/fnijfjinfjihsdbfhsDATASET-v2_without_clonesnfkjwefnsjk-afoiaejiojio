//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 256

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Strip leading and trailing spaces
    while (*p && isspace(*p))
    {
        p++;
    }

    // Remove all non-ASCII characters
    while (*q)
    {
        if (!isalnum(*q) && *q != '-')
        {
            *q = '\0';
        }
        else
        {
            q++;
        }
    }

    // Normalize case
    char *u = url;
    while (*u)
    {
        *u = tolower(*u);
        u++;
    }

    // Return the sanitized URL
    return url;
}

int main()
{
    char url[MAX_URL_LEN] = "This is a url with lots of crap!$$%^&*()";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}