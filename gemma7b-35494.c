//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;
    char buf[MAX_BUFFER_SIZE];

    // Remove leading and trailing spaces
    while (*p && isspace(*p))
    {
        p++;
    }
    while (*q && isspace(*q))
    {
        q--;
    }

    // Normalize case and remove special characters
    strcpy(buf, p);
    char *r = buf;
    while (*r)
    {
        if (isupper(*r))
        {
            *r = tolower(*r);
        }
        else if (*r == '/' || *r == '\\' || *r == ':' || *r == '*' || *r == '"')
        {
            *r = '_';
        }
        r++;
    }

    // Replace encoded characters with their decoded equivalents
    char *t = buf;
    while (*t)
    {
        if (*t == '%')
        {
            char hex1 = t[1];
            char hex2 = t[2];
            int code = (hex1 - 'a') * 16 + hex2 - 'a' + 32;
            *t = (char)code;
        }
        t++;
    }

    // Trim unnecessary characters
    char *s = buf;
    while (*s && !isalnum(*s))
    {
        s++;
    }
    if (s != buf)
    {
        *s = '\0';
    }

    // Copy sanitized URL to original buffer
    strcpy(url, buf);
}

int main()
{
    char url[MAX_BUFFER_SIZE] = "This is a url with some special characters!%20";
    sanitize_url(url);
    printf("%s\n", url);

    return 0;
}