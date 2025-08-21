//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_URL_LEN 4096

int is_valid_url(char* url) {
    int len = strlen(url);
    if (len < 7 || len > MAX_URL_LEN) {
        return 0;
    }
    if (url[0]!= 'h' || url[1]!= 't' || url[2]!= 't' || url[3]!= 'p' || url[4]!= ':') {
        return 0;
    }
    if (url[5]!= '/' || url[6]!= '/') {
        return 0;
    }
    for (int i = 7; i < len; i++) {
        if (!isalnum(url[i]) && url[i]!= '.' && url[i]!= '-' && url[i]!= '_') {
            return 0;
        }
    }
    return 1;
}

void sanitize_url(char* url) {
    int len = strlen(url);
    if (len < 7 || len > MAX_URL_LEN) {
        printf("Invalid URL length.\n");
        exit(1);
    }
    if (url[0]!= 'h' || url[1]!= 't' || url[2]!= 't' || url[3]!= 'p' || url[4]!= ':') {
        printf("Invalid URL format.\n");
        exit(1);
    }
    if (url[5]!= '/' || url[6]!= '/') {
        printf("Invalid URL format.\n");
        exit(1);
    }
    for (int i = 7; i < len; i++) {
        if (!isalnum(url[i]) && url[i]!= '.' && url[i]!= '-' && url[i]!= '_') {
            printf("Invalid URL format.\n");
            exit(1);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s URL\n", argv[0]);
        exit(1);
    }
    char* url = argv[1];
    sanitize_url(url);
    printf("Sanitized URL: %s\n", url);
    return 0;
}