//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 255

void sanitize_url(char *url)
{
    char *ptr = url;
    char *start = NULL;
    int i = 0;

    // Normalize the URL by removing leading and trailing spaces
    while (*ptr && isspace(*ptr))
    {
        ptr++;
    }

    // Find the start of the actual URL
    while (*ptr && !isalnum(*ptr))
    {
        ptr++;
    }

    // If the URL starts with a valid character, copy it to the beginning
    if (start)
    {
        memcpy(url, start, ptr - start);
    }

    // Remove all non-alphanumeric characters
    while (*ptr)
    {
        if (!isalnum(*ptr))
        {
            *ptr = '\0';
        }
        ptr++;
    }

    // Convert remaining uppercase letters to lowercase
    for (i = 0; url[i] && url[i] != '\0'; i++)
    {
        url[i] = tolower(url[i]);
    }

    // Return the sanitized URL
    return;
}

int main()
{
    char url[MAX_URL_LEN] = "  abc://My-Web-Site.com/path?query#fragment  ";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}