//MISTRAL-7B DATASET v1.0 Category: URL Sanitizer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LEN 256

typedef struct {
    char str[MAX_LEN];
    bool isValid;
} URL_t;

void sanitizeURL(URL_t *url) {
    int i = 0;
    int j = 0;
    int len = strlen(url->str);

    // Remove leading whitespaces
    while (i < len && isspace(url->str[i])) {
        i++;
    }

    // Sanitize URL
    for (; i < len; i++) {
        if (url->str[i] == '&' && (i > 0 && url->str[i - 1] != '=') && (i < len - 1 && url->str[i + 1] != '=')) {
            // Remove invalid '&'
            memmove(&url->str[i], &url->str[i + 1], len - i);
            len -= 1;
            url->str[len] = '\0';
            i--;
            continue;
        }

        if (url->str[i] == '=') {
            // Remove following '='
            memmove(&url->str[i], &url->str[i + 1], len - i);
            len -= 1;
            url->str[len] = '\0';
            i--;
            continue;
        }

        if (url->str[i] == '+' && (i > 0 && (url->str[i - 1] == '=' || isalnum(url->str[i - 1])))) {
            // Replace '+' with ' '
            url->str[i] = ' ';
            continue;
        }

        if (i != j) {
            url->str[j] = url->str[i];
            j++;
        }
    }

    url->isValid = true;
    url->str[j] = '\0';
}

int main() {
    char rawURL[MAX_LEN];
    URL_t url;

    printf("Enter a URL: ");
    fgets(rawURL, MAX_LEN, stdin);

    strcpy(url.str, rawURL);

    sanitizeURL(&url);

    if (url.isValid) {
        printf("Sanitized URL: %s\n", url.str);
    } else {
        printf("Invalid URL\n");
    }

    return 0;
}