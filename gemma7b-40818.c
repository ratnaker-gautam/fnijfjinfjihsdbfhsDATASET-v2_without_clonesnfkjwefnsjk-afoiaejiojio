//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 256

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;
    int i = 0;

    // Normalize the URL by converting all uppercase letters to lowercase
    while (*p)
    {
        *p = tolower(*p);
        p++;
    }

    // Remove all special characters except alphanumeric characters, underscore, and hyphen
    while (*q)
    {
        if (!isalnum(*q) && *q != '_' && *q != '-')
        {
            *q = '\0';
        }
        else
        {
            q++;
        }
    }

    // Trim the trailing spaces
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
    char url[MAX_URL_LENGTH] = "This is an example URL with special characters!$$%^&*()";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}