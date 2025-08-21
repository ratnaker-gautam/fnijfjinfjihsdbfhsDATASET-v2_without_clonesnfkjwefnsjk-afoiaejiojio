//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;
    char ch;

    // Strip leading and trailing spaces
    while (*p == ' ') {
        p++;
    }
    while (*p == ' ') {
        p--;
    }

    // Convert uppercase letters to lowercase
    while (*p) {
        ch = toupper(*p);
        if (ch - 'A' < 26) {
            *p = tolower(*p);
        }
        p++;
    }

    // Remove invalid characters
    while (*q) {
        if (!isalnum(*q) && *q != '-' && *q != '_') {
            *q = '\0';
        } else {
            q++;
        }
    }

    // Normalize special characters
    *p = strchr(url, '.');
    if (*p) {
        while (*p) {
            if (*p == '.') {
                *p = '\0';
            } else {
                p++;
            }
        }
    }

    // Return the sanitized URL
    return;
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with lots of special characters!?!?!#$%^&*()";

    sanitize_url(url);

    printf("%s\n", url);

    return 0;
}