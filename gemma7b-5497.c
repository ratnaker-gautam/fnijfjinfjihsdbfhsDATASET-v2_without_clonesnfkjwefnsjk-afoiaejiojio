//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: portable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

char* sanitize_url(char* url)
{
    char* sanitized_url = malloc(MAX_URL_LENGTH);
    if (sanitized_url == NULL)
    {
        return NULL;
    }

    char* p = url;
    char* q = sanitized_url;

    // Convert the URL to lowercase
    while (*p)
    {
        *q = tolower(*p);
        p++;
        q++;
    }

    // Remove special characters
    p = sanitized_url;
    while (*p)
    {
        if (!isalnum(*p) && *p != '-' && *p != '_')
        {
            *p = '\0';
        }
        else
        {
            p++;
        }
    }

    // Trim leading and trailing whitespace
    p = sanitized_url;
    while (isspace(*p))
    {
        p++;
    }

    q = sanitized_url + strlen(p) - 1;
    while (isspace(*q))
    {
        q--;
    }

    // Return the sanitized URL
    return sanitized_url;
}

int main()
{
    char* url = "This is a URL with special characters!#$%^&*";
    char* sanitized_url = sanitize_url(url);

    if (sanitized_url)
    {
        printf("Sanitized URL: %s\n", sanitized_url);
        free(sanitized_url);
    }

    return 0;
}