//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 2048

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Eat the leading "://"
    if (*p == '/')
    {
        p++;
    }

    // Strip the trailing "/"
    if (p[strlen(p) - 1] == '/')
    {
        p[strlen(p) - 1] = '\0';
    }

    // Replace all "//" with "/"
    while (q = strstr(p, "//"))
    {
        strcpy(q, "/");
        p = q + 1;
    }

    // Normalize case
    char upper_url[MAX_URL_LENGTH];
    strcpy(upper_url, url);
    for (p = upper_url; *p; p++)
    {
        *p = toupper(*p);
    }

    // Return the sanitized URL
    strcpy(url, upper_url);
}

int main()
{
    char url[MAX_URL_LENGTH] = "abc://user:pass@example.com/foo/bar/";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}