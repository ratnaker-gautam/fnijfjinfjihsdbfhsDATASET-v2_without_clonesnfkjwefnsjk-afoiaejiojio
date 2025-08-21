//Falcon2-11B DATASET v1.0 Category: URL Sanitizer ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int is_valid_url(char *url) {
    int i = 0;
    int valid_chars = 0;

    // Check for valid characters
    while (url[i]!= '\0') {
        if (!isalnum(url[i])) {
            return 0;
        }
        valid_chars++;
        i++;
    }

    // Check for valid characters and special characters
    while (url[i]!= '\0') {
        if (!isalnum(url[i]) && url[i]!= '-' && url[i]!= '_' && url[i]!= '.') {
            return 0;
        }
        valid_chars++;
        i++;
    }

    // Check for valid characters and special characters
    while (url[i]!= '\0') {
        if (!isalnum(url[i]) && url[i]!= '-' && url[i]!= '_' && url[i]!= '.') {
            return 0;
        }
        valid_chars++;
        i++;
    }

    // Check for valid characters and special characters
    while (url[i]!= '\0') {
        if (!isalnum(url[i]) && url[i]!= '-' && url[i]!= '_' && url[i]!= '.') {
            return 0;
        }
        valid_chars++;
        i++;
    }

    return valid_chars > 0;
}

int main() {
    char url[100];
    printf("Enter a URL: ");
    fgets(url, sizeof(url), stdin);
    url[strcspn(url, "\n")] = '\0';

    if (is_valid_url(url)) {
        printf("URL is valid.\n");
    } else {
        printf("URL is not valid.\n");
    }

    return 0;
}