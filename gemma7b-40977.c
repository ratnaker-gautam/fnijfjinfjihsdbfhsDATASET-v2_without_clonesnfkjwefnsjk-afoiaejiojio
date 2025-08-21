//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 256

void sanitize_url(char *url)
{
    char *ptr = url;
    char *start = NULL;
    char *end = NULL;

    // Strip leading and trailing spaces
    while (*ptr && isspace(*ptr))
    {
        ptr++;
    }

    // Find the start of the valid URL
    while (*ptr && !isalnum(*ptr) && *ptr != ':')
    {
        ptr++;
    }

    // Find the end of the valid URL
    end = strchr(ptr, ';');
    if (!end)
    {
        end = strchr(ptr, '#');
    }

    // If the URL is too long, truncate it
    if (end - ptr > MAX_URL_LENGTH - 1)
    {
        end = ptr + MAX_URL_LENGTH - 1;
    }

    // Remove all special characters
    ptr = start;
    while (ptr && *ptr)
    {
        if (!isalnum(*ptr) && *ptr != '-' && *ptr != '_')
        {
            *ptr = '\0';
        }
        ptr++;
    }

    // Normalize the remaining characters
    ptr = start;
    while (ptr && *ptr)
    {
        *ptr = tolower(*ptr);
        ptr++;
    }
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with lots of special characters!?!?";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}