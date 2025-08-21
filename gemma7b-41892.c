//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Remove all special characters
    while (*p)
    {
        if (*p >= 'a' && *p <= 'z')
        {
            *q = *p;
            q++;
        }
        else if (*p >= 'A' && *p <= 'Z')
        {
            *q = *p;
            q++;
        }
        else if (*p >= '0' && *p <= '9')
        {
            *q = *p;
            q++;
        }
        else if (*p == '-' || *p == '_')
        {
            *q = *p;
            q++;
        }
        else if (*p == '.')
        {
            *q = *p;
            q++;
        }
        else if (*p == '/')
        {
            *q = *p;
            q++;
        }
        else if (*p == '?')
        {
            *q = *p;
            q++;
        }
        else if (*p == '&')
        {
            *q = *p;
            q++;
        }
        else if (*p == '=')
        {
            *q = *p;
            q++;
        }
        else if (*p == '#')
        {
            *q = *p;
            q++;
        }
        else
        {
            *q = '\0';
            break;
        }

        p++;
    }

    // Remove extra spaces
    while (q > url && *(q - 1) == ' ')
    {
        *(q - 1) = '\0';
        q--;
    }

    // Trim trailing slash
    if (url[strlen(url) - 1] == '/')
    {
        url[strlen(url) - 1] = '\0';
    }
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a really long URL with lots of special characters and spaces!#!";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}