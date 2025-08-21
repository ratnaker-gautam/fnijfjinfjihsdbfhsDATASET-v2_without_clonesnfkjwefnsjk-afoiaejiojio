//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 256

int main()
{
    char url[MAX_URL_LEN];

    printf("Enter a URL: ");
    fgets(url, MAX_URL_LEN, stdin);

    // Strip whitespace from the end of the URL
    url[strcspn(url, "\r\n")] = '\0';

    // Normalize the URL
    char normalized_url[MAX_URL_LEN];
    normalize_url(url, normalized_url);

    // Print the normalized URL
    printf("Normalized URL: %s\n", normalized_url);

    return 0;
}

void normalize_url(char *url, char *normalized_url)
{
    char *p = url;
    char *q = normalized_url;

    // Convert the URL to lowercase
    for (; *p; p++)
    {
        *q = tolower(*p);
        q++;
    }

    // Remove unnecessary characters
    p = strchr(url, '?');
    if (p)
    {
        *q = strchr(url, '&');
        if (q)
        {
            *q = '\0';
        }
    }

    // Remove trailing slashes
    p = strrchr(url, '/');
    if (p && p != url)
    {
        *p = '\0';
    }

    // Copy the normalized URL
    strcpy(normalized_url, url);
}