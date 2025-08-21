//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

int main()
{
    char url[MAX_URL_LENGTH];
    printf("Enter a URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);

    // Strip whitespace from the URL
    char *p = strchr(url, ' ');
    if (p)
    {
        *p = '\0';
    }

    // Normalize the URL
    char normalized_url[MAX_URL_LENGTH];
    normalize_url(url, normalized_url);

    // Print the normalized URL
    printf("Normalized URL: %s\n", normalized_url);

    return 0;
}

void normalize_url(char *url, char *normalized_url)
{
    char *p = url;
    int i = 0;
    normalized_url[0] = '\0';

    // Iterate over the URL characters
    while (*p)
    {
        // Ignore whitespace and special characters
        if (!isalnum(*p) && *p != '-' && *p != '_')
        {
            continue;
        }

        // Convert lowercase letters to uppercase
        if (islower(*p))
        {
            *p = toupper(*p);
        }

        // Append the character to the normalized URL
        normalized_url[i++] = *p;
    }

    // Null-terminate the normalized URL
    normalized_url[i] = '\0';
}