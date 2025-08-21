//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    int i, length = strlen(url);
    char normalized_url[MAX_URL_LENGTH];

    // Normalize the URL by removing all special characters
    for (i = 0; i < length; i++)
    {
        if ((url[i] >= 'a' && url[i] <= 'z') || (url[i] >= 'A' && url[i] <= 'Z') || (url[i] >= '0' && url[i] <= '9') || url[i] == '_')
        {
            normalized_url[i] = url[i];
        }
        else
        {
            normalized_url[i] = '_';
        }
    }

    // Replace all consecutive underscores with a single underscore
    for (i = 0; i < length; i++)
    {
        if (normalized_url[i] == '_')
        {
            if (normalized_url[i - 1] == '_')
            {
                normalized_url[i] = '_';
            }
        }
    }

    // Copy the normalized URL to the original URL
    strcpy(url, normalized_url);
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a url with special characters!#$%^&*";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}