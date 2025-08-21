//Falcon2-11B DATASET v1.0 Category: URL Sanitizer ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 256

int is_valid_url(const char* url) {
    const char* scheme = strchr(url, ':');
    const char* host = strchr(scheme + 1, '/');
    const char* path = host + 1;
    const char* query = strchr(path, '?');
    const char* fragment = query + 1;

    if (strlen(url) > MAX_URL_LENGTH)
        return 0;

    if (scheme == NULL || host == NULL || path == NULL || query == NULL || fragment == NULL)
        return 0;

    if (strcasecmp(scheme, "http") && strcasecmp(scheme, "https"))
        return 0;

    if (strlen(host) == 0)
        return 0;

    if (strcasecmp(host, "www.") && strcasecmp(host, "https://") && strcasecmp(host, "http://"))
        return 0;

    if (strchr(path, '?')!= NULL)
        return 0;

    if (strchr(path, '#')!= NULL)
        return 0;

    if (strcasecmp(path, "/")!= 0)
        return 0;

    if (strlen(query) > 0 && strchr(query, '&') == NULL)
        return 0;

    if (strlen(fragment) > 0 && strchr(fragment, '#') == NULL)
        return 0;

    return 1;
}

int main() {
    const char* url = "http://www.example.com/path?query=1#fragment";

    if (is_valid_url(url))
        printf("Valid URL\n");
    else
        printf("Invalid URL\n");

    return 0;
}