//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

int is_valid_url(char* url) {
    char* protocol = strtok(url, "://");
    if (protocol == NULL) {
        return 0;
    }

    if (strcasecmp(protocol, "http")!= 0 && strcasecmp(protocol, "https")!= 0) {
        return 0;
    }

    char* domain = strtok(NULL, "/");
    if (domain == NULL) {
        return 0;
    }

    int domain_length = strlen(domain);
    if (domain_length <= 1 || domain_length >= MAX_URL_LENGTH) {
        return 0;
    }

    for (int i = 0; i < domain_length; i++) {
        char c = domain[i];
        if (!isalnum(c) && c!= '-') {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input_url[MAX_URL_LENGTH];

    printf("Enter a URL: ");
    fgets(input_url, MAX_URL_LENGTH, stdin);

    if (is_valid_url(input_url)) {
        printf("Valid URL\n");
    } else {
        printf("Invalid URL\n");
    }

    return 0;
}