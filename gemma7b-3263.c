//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Remove all non-alphanumeric characters
    while (*p)
    {
        if (!isalnum(*p))
        {
            *q = p;
            *q = '\0';
        }
        else
        {
            q++;
        }
        p++;
    }

    // Normalize case
    for (p = url; *p; p++)
    {
        *p = tolower(*p);
    }

    // Trim trailing slash
    if (url[strlen(url) - 1] == '/')
    {
        url[strlen(url) - 1] = '\0';
    }
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is an example URL with lots of special characters!$/&*()_+-={}[]|\\?#";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}