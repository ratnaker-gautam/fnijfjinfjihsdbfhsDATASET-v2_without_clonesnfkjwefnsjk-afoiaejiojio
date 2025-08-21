//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 256

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Convert all characters to lowercase
    while (*p)
    {
        *p = tolower(*p);
        p++;
    }

    // Remove all non-alphanumeric characters
    while (*q)
    {
        if (!isalnum(*q))
        {
            *q = '\0';
        }
        else
        {
            q++;
        }
    }

    // Trim trailing whitespace
    while (url[strlen(url) - 1] == ' ')
    {
        url[strlen(url) - 1] = '\0';
    }

    // Return the sanitized URL
    return;
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a URL with lots of special characters!#$%^&*()_+-={}[]|\\";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}