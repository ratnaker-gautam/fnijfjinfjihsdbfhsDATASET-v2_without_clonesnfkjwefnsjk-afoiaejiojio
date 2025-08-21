//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LEN 255

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;

    // Strip leading and trailing spaces
    while (*p == ' ') {
        p++;
    }
    while (*q != '\0' && *q != ' ') {
        q++;
    }

    // Normalize case
    char upper_url[MAX_URL_LEN];
    strcpy(upper_url, p);
    char lower_url[MAX_URL_LEN];
    strcpy(lower_url, p);
    char *up = upper_url;
    char *lo = lower_url;
    while (*up) {
        *lo = tolower(*up);
        up++;
        lo++;
    }

    // Remove invalid characters
    char invalid_chars[] = {"!()\\[\\]{}|\\:*\"'<>,?"};
    for (int i = 0; invalid_chars[i] != '\0'; i++) {
        while (*p && *p != invalid_chars[i]) {
            p++;
        }
    }

    // Trim trailing spaces
    while (*p && *p == ' ') {
        p--;
    }

    // Copy sanitized URL to original buffer
    strcpy(url, p + 1);
}

int main()
{
    char url[MAX_URL_LEN] = "  abc!()  /path?query=param&  ";
    sanitize_url(url);
    printf("%s\n", url);

    return 0;
}