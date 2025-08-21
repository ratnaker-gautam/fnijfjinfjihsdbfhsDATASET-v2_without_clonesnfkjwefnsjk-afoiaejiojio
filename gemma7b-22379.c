//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 256

char *sanitize_url(char *url)
{
    char *p = url;
    char *q = url;
    char *r = NULL;

    // Normalize the URL by converting all uppercase letters to lowercase
    while (*p)
    {
        *p = tolower(*p);
        p++;
    }

    // Remove all special characters and spaces
    while (*q)
    {
        if (!isalnum(*q) && *q != '-' && *q != '_')
        {
            r = strchr(q, '/');
            if (r)
            {
                *r = '\0';
            }
            else
            {
                *q = '\0';
            }
        }
        else
        {
            q++;
        }
    }

    // Trim the trailing slash if it exists
    if (r && r - url == 1)
    {
        *r = '\0';
    }

    // Return the sanitized URL
    return url;
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with special characters!$/&*()";
    char *sanitized_url = sanitize_url(url);

    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}