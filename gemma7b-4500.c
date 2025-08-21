//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 256

char *sanitize_url(char *url)
{
    char *normalized_url = NULL;
    char *p = NULL;
    int length = 0;
    int i = 0;
    int valid_chars = 0;

    if (!url)
    {
        return NULL;
    }

    length = strlen(url);

    if (length > MAX_URL_LENGTH)
    {
        return NULL;
    }

    normalized_url = malloc(length + 1);

    if (!normalized_url)
    {
        return NULL;
    }

    p = normalized_url;

    for (i = 0; i < length; i++)
    {
        if (isalnum(url[i]) || url[i] == '-' || url[i] == '_')
        {
            valid_chars = 1;
            *p++ = url[i];
        }
        else if (valid_chars)
        {
            *p++ = '-';
            valid_chars = 0;
        }
    }

    if (valid_chars)
    {
        *p++ = '-';
    }

    *p = '\0';

    return normalized_url;
}

int main()
{
    char *url = "This is a sample URL with special characters!";
    char *normalized_url = sanitize_url(url);

    if (normalized_url)
    {
        printf("Normalized URL: %s\n", normalized_url);
        free(normalized_url);
    }
    else
    {
        printf("Error sanitizing URL.\n");
    }

    return 0;
}