//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define MAX_URL_LEN 2048

int is_valid_url(char *url) {
    int len = strlen(url);
    if (len < 7 || len > MAX_URL_LEN) {
        return 0;
    }
    if (url[0]!= 'h' || url[1]!= 't' || url[2]!= 't' || url[3]!= 'p' || url[4]!='s') {
        return 0;
    }
    if (url[5]!= ':' || url[6]!= '/') {
        return 0;
    }
    char *host_start = url + 7;
    char *host_end = strchr(host_start, '/');
    if (host_end == NULL) {
        return 0;
    }
    int host_len = host_end - host_start;
    if (host_len < 1 || host_len > MAX_URL_LEN - 7) {
        return 0;
    }
    if (strspn(host_start, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-.")!= host_len) {
        return 0;
    }
    return 1;
}

void sanitize_url(char *url) {
    int len = strlen(url);
    if (len == 0) {
        return;
    }
    if (len >= MAX_URL_LEN) {
        url[MAX_URL_LEN - 1] = '\0';
        printf("WARNING: URL truncated to %d characters.\n", MAX_URL_LEN - 1);
    }
    if (is_valid_url(url)) {
        return;
    }
    printf("ERROR: Invalid URL '%s'.\n", url);
    exit(1);
}

int main() {
    char url[MAX_URL_LEN];
    printf("Enter a URL to sanitize: ");
    fgets(url, MAX_URL_LEN, stdin);
    sanitize_url(url);
    printf("Sanitized URL: %s\n", url);
    return 0;
}