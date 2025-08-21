//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 2048

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Remove all leading and trailing whitespace
    while (*p && (*p == ' ' || *p == '\t' || *p == '\n')) {
        *p++ = '\0';
    }

    // Normalize case
    while (*q) {
        *q = tolower(*q);
        q++;
    }

    // Remove invalid characters
    p = url;
    while (*p) {
        if (!((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9') || *p == '-' || *p == '_')) {
            *p = '\0';
        }
        p++;
    }

    // Remove repeated characters
    q = url;
    p = url;
    while (*p) {
        int count = 1;
        while (*q && *q == *p) {
            count++;
            q++;
        }
        if (count > 1) {
            *p = '\0';
        }
        p++;
    }

    // Trim trailing whitespace
    while (*url && *url == '\0') {
        url--;
    }

    // Return sanitized URL
    return;
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is a sample URL with some invalid characters and repeated characters!";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}