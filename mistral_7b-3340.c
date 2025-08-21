//MISTRAL-7B DATASET v1.0 Category: URL Sanitizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LEN 1024

void sanitize_url(char *url, int len) {
    if (len <= 0) {
        url[0] = '\0';
        return;
    }

    if (isalnum(url[0]) || (url[0] == ':' && isalnum(url[1])) || url[0] == '/') {
        sanitize_url(url + 1, len - 1);
    } else {
        int i = 0;

        while (i < len && (url[i] != '?' && url[i] != '#')) {
            if (isalnum(url[i]) || url[i] == '.' || url[i] == '/') {
                url[i] = tolower(url[i]);
            }
            i++;
        }

        if (url[i] == '?') {
            int j = i + 1;
            while (url[j] != '\0') {
                if (isalnum(url[j])) {
                    url[j] = tolower(url[j]);
                }
                j++;
            }
        }

        url[i] = '\0';
    }

    if (len > 0 && url[len - 1] == '/') {
        url[len - 1] = '\0';
        sanitize_url(url, len - 1);
        strcat(url, "/");
    }
}

int main() {
    char input[MAX_LEN];
    char output[MAX_LEN];

    printf("Enter a URL: ");
    fgets(input, MAX_LEN, stdin);

    input[strcspn(input, "\n")] = '\0';

    sanitize_url(input, strlen(input));

    strcpy(output, input);

    printf("Sanitized URL: %s\n", output);

    return 0;
}