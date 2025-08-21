//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;
    char *r = NULL;
    int i = 0;

    // Remove all special characters and spaces
    while (*p)
    {
        if (!isalnum(*p) && *p != '-' && *p != '_')
        {
            r = strchr(q, *p);
            if (r)
            {
                *r = '\0';
                q = r;
            }
        }
        else
        {
            *q = *p;
            q++;
        }
        p++;
    }

    // Trim trailing spaces
    while (url[i] == ' ')
    {
        url[i] = '\0';
        i--;
    }

    // Return the sanitized URL
    return;
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with special characters and spaces!#!$%^&*()";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}