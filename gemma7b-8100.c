//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: energetic
#include <stdio.h>
#include <string.h>

#define MAX_URL_LENGTH 255

int main()
{
    char url[MAX_URL_LENGTH];

    printf("Enter a URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);

    // Normalize the URL
    char normalized_url[MAX_URL_LENGTH];
    normalize_url(url, normalized_url);

    // Print the normalized URL
    printf("Normalized URL: %s\n", normalized_url);

    return 0;
}

void normalize_url(char *url, char *normalized_url)
{
    // Remove unnecessary characters
    char *p = url;
    char *q = normalized_url;
    while (*p)
    {
        if (*p >= 'a' && *p <= 'z')
        {
            *q = *p;
            q++;
        }
        else if (*p == '/' || *p == '\\' || *p == '?')
        {
            *q = *p;
            q++;
        }
        p++;
    }

    // Replace relative URLs with absolute ones
    if (normalized_url[0] == '/' && normalized_url[1] == '/')
    {
        sprintf(normalized_url, "http://localhost:%s%s", 8080, normalized_url);
    }

    // Add a trailing slash if necessary
    if (normalized_url[strlen(normalized_url) - 1] != '/')
    {
        strcat(normalized_url, "/");
    }
}