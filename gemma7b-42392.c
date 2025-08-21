//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;
    char *r = NULL;

    while (*p)
    {
        if (!isalnum(*p) && *p != '-' && *p != '_')
        {
            r = strchr(p, '/');
            if (r)
            {
                *r = '\0';
            }
            else
            {
                *p = '\0';
            }
        }
        else
        {
            p++;
        }
    }

    if (r)
    {
        q = strchr(url, '/');
        if (q)
        {
            *q = '\0';
        }
    }

    return;
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a URL with lots of special characters!#$%^&*()_+-={}[]|\\";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}