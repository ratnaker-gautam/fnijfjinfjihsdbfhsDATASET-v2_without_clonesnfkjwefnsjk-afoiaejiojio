//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 1024

int is_valid_url(char *url) {
    int i, j, k;
    char *scheme = "http://";
    char *delimiter = "://";
    char *host = "";
    char *port = "";
    char *path = "";
    char *query = "";
    char *fragment = "";
    int scheme_len = strlen(scheme);
    int delimiter_len = strlen(delimiter);
    int host_len = 0;
    int port_len = 0;
    int path_len = 0;
    int query_len = 0;
    int fragment_len = 0;

    for (i = 0, j = 0; i < strlen(url); i++) {
        if (url[i] == ':') {
            if (j == 0) {
                scheme = &url[i + 1];
                j = scheme_len;
            } else if (j == scheme_len) {
                host = &url[i + 1];
            } else if (j == scheme_len + host_len) {
                port = &url[i + 1];
            } else if (j == scheme_len + host_len + port_len) {
                path = &url[i + 1];
            } else if (j == scheme_len + host_len + path_len + 1) {
                query = &url[i + 1];
            } else if (j == scheme_len + host_len + path_len + query_len + 1) {
                fragment = &url[i + 1];
            }
            j++;
        }
    }

    if (strncasecmp(scheme, "http", scheme_len)!= 0) {
        return 0;
    }

    if (host_len == 0) {
        return 0;
    }

    if (port_len > 0 &&!isdigit(port[0])) {
        return 0;
    }

    if (path_len == 0 || path[0]!= '/') {
        return 0;
    }

    if (query_len > 0 && query[0]!= '?') {
        return 0;
    }

    if (fragment_len > 0 && fragment[0]!= '#') {
        return 0;
    }

    return 1;
}

int main() {
    char url[MAX_URL_LENGTH];
    printf("Enter a URL: ");
    scanf("%s", url);

    if (is_valid_url(url)) {
        printf("Valid URL\n");
    } else {
        printf("Invalid URL\n");
    }

    return 0;
}