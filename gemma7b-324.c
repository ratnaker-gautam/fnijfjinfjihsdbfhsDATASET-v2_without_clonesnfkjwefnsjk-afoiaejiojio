//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *p = url;
    char *q = NULL;
    int i = 0;
    int flag = 0;

    // Remove unnecessary characters
    while (*p)
    {
        if (isalnum(*p) || *p == '-' || *p == '_')
        {
            q = p;
            flag = 1;
        }
        else if (flag)
        {
            *q = '_';
            flag = 0;
        }
        p++;
    }

    // Normalize case
    for (i = 0; i < strlen(url); i++)
    {
        url[i] = tolower(url[i]);
    }

    // Truncate if URL length exceeds limit
    if (strlen(url) > MAX_URL_LENGTH)
    {
        url[MAX_URL_LENGTH - 1] = '\0';
    }
}

int main()
{
    char url[MAX_URL_LENGTH] = "abc!@#$%^&*()_+-";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}