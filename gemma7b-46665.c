//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *ptr = url;
    char *start = NULL;
    char *end = NULL;

    // Remove leading and trailing spaces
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
    end = strchr(ptr, ';') ? strchr(ptr, ';') : strchr(ptr, '#');

    // Remove invalid characters
    if (start)
    {
        memcpy(start, ptr, end - start);
    }

    // Normalize the URL
    url = realloc(url, MAX_URL_LENGTH);
    snprintf(url, MAX_URL_LENGTH, "%s", start);

    // Return the sanitized URL
    return url;
}

int main()
{
    char *url = "  foo:bar;baz#hello  ";

    sanitize_url(url);

    printf("%s\n", url);

    free(url);

    return 0;
}