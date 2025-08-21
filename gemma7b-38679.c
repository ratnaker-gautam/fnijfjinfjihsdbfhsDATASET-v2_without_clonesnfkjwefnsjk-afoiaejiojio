//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 255

int main()
{
    char url[MAX_URL_LENGTH];

    printf("Enter a URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);

    // Remove trailing newline character
    url[strcspn(url, "\n")] = '\0';

    // Normalize URL
    char normalized_url[MAX_URL_LENGTH];
    normalize_url(url, normalized_url);

    // Print normalized URL
    printf("Normalized URL: %s\n", normalized_url);

    return 0;
}

void normalize_url(char *url, char *normalized_url)
{
    int i = 0;
    int j = 0;
    int length = strlen(url);

    normalized_url[0] = '\0';

    // Iterate over the URL and remove invalid characters
    for (i = 0; i < length; i++)
    {
        if ((url[i] >= 'a' && url[i] <= 'z') ||
            (url[i] >= 'A' && url[i] <= 'Z') ||
            (url[i] >= '0' && url[i] <= '9') ||
            (url[i] == '-' || url[i] == '_') ||
            (url[i] == '.'))
        {
            normalized_url[j++] = url[i];
        }
    }

    // Add a trailing slash if necessary
    if (normalized_url[j - 1] != '/')
    {
        normalized_url[j++] = '/';
    }

    // Null terminate the string
    normalized_url[j] = '\0';
}