//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 256

int main()
{
    char url[MAX_URL_LENGTH];
    printf("Enter a URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);

    // Remove invalid characters from the URL
    char *p = url;
    char *s = strpbrk(p, "<>\"\\^|\\?*()[]_`{}|");
    if (s)
    {
        *s = '\0';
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
    // Remove unnecessary characters from the URL
    char *p = url;
    char *s = strstr(p, "://");
    if (s)
    {
        *s = '\0';
    }

    // Convert the URL to lowercase
    char *t = normalized_url;
    strcpy(t, url);
    char *u = t;
    while (*u)
    {
        *u = tolower(*u);
        u++;
    }

    // Normalize the hostname
    char *h = strchr(normalized_url, '/');
    if (h)
    {
        *h = '\0';
    }

    // Add the normalized URL to the output
    strcpy(normalized_url, normalized_url);
}