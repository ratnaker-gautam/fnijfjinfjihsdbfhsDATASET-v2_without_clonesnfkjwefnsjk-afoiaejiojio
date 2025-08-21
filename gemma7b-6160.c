//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;
    int flag = 0;

    // Strip leading and trailing spaces
    while (*p && isspace(*p))
    {
        p++;
    }
    while (*q && isspace(*q))
    {
        q--;
    }

    // Remove invalid characters
    while (*p)
    {
        if (!isalnum(*p) && *p != '-' && *p != '_')
        {
            flag = 1;
            break;
        }
        p++;
    }

    // Remove invalid characters from the end
    if (flag)
    {
        q = url;
        while (*q)
        {
            if (isalnum(*q) || *q == '-' || *q == '_')
            {
                q++;
            }
            else
            {
                break;
            }
        }
    }

    // Copy the sanitized URL to the original buffer
    strcpy(url, q);

    // Null terminate the string
    url[MAX_URL_LENGTH - 1] = '\0';
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is an example URL with invalid characters!";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}