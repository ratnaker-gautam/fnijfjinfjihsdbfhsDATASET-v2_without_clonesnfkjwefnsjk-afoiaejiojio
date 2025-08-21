//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 256

void sanitize_url(char *url)
{
    char *p = url;
    char *start = url;
    char *end = url + MAX_URL_LENGTH - 1;

    // Remove leading and trailing whitespace
    while (*p && isspace(*p)) {
        p++;
    }
    while (end - p >= 0 && isspace(*(end - 1))) {
        end--;
    }

    // Convert uppercase letters to lowercase
    p = start;
    while (p <= end) {
        *p = tolower(*p);
        p++;
    }

    // Remove special characters
    p = start;
    while (p <= end) {
        if (*p >= 'a' && *p <= 'z') {
            *p = '_';
        } else if (*p >= 'A' && *p <= 'Z') {
            *p = '_';
        } else if (*p == '/' || *p == '\\' || *p == '*' || *p == '(' || *p == ')') {
            *p = '_';
        }
        p++;
    }

    // Trim trailing underscores
    while (end - p >= 0 && *p == '_') {
        end--;
    }

    // Null-terminate the sanitized URL
    *(end + 1) = '\0';
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with special characters and whitespace.";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}