//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Strip leading and trailing spaces
    while (*p == ' ')
    {
        p++;
    }
    while (*q && *q != ' ')
    {
        q++;
    }

    // Remove invalid characters
    q = p;
    while (*q)
    {
        if (*q < 'a' || *q > 'z')
        {
            *q = '\0';
        }
        else
        {
            q++;
        }
    }

    // Convert uppercase letters to lowercase
    q = p;
    while (*q)
    {
        if (*q >= 'A' && *q <= 'Z')
        {
            *q = *q - 32;
        }
        q++;
    }

    // Print sanitized URL
    printf("Sanitized URL: %s\n", p);
}

int main()
{
    char url[100] = "  This is a URL with invalid characters and spaces.  ";

    sanitize_url(url);

    return 0;
}