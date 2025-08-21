//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 256

char *sanitize_url(char *url)
{
    char *normalized_url = malloc(MAX_URL_LENGTH);
    char *ptr = normalized_url;

    // Normalize the URL by removing all special characters
    for (char *p = url; *p; p++)
    {
        if (*p >= 0x80)
        {
            continue;
        }

        switch (*p)
        {
            case '/':
            case '?':
            case '&':
            case '#':
            case '=':
            case '$':
            case '%':
            case '*':
            case '"':
            case '\\':
            case '(':
            case ')':
            case '[':
            case ']':
            case '{':
            case '}':
                *ptr++ = '_';
                break;
            default:
                *ptr++ = *p;
                break;
        }
    }

    // Remove unnecessary trailing slashes
    while (ptr[-1] == '/')
    {
        ptr--;
    }

    *ptr = '\0';

    return normalized_url;
}

int main()
{
    char *url = "This is a sample URL with special characters!/#&*";
    char *normalized_url = sanitize_url(url);

    printf("Original URL: %s\n", url);
    printf("Normalized URL: %s\n", normalized_url);

    free(normalized_url);

    return 0;
}