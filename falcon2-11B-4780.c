//Falcon2-11B DATASET v1.0 Category: URL Sanitizer ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_URL_LEN 256

int sanitizeURL(char* url, int url_len) {
    int i;
    char url_sanitized[MAX_URL_LEN];
    
    if (url_len > MAX_URL_LEN) {
        fprintf(stderr, "URL is too long.\n");
        return -1;
    }
    
    for (i = 0; i < url_len; i++) {
        if (url[i] == '%') {
            int hex_val = (url[i + 1] << 4) | (url[i + 2] & 0xF);
            if (hex_val >= 0 && hex_val <= 0x1F) {
                url_sanitized[i] = url[i];
            } else {
                url_sanitized[i] = '%';
                url_sanitized[i + 1] = hex_val > 9? ('A' + hex_val - 10) : ('0' + hex_val);
                url_sanitized[i + 2] = hex_val > 9? ('A' + hex_val - 10) : ('0' + hex_val);
            }
            i += 3;
        } else {
            url_sanitized[i] = url[i];
        }
    }
    
    url_sanitized[i] = '\0';
    printf("Sanitized URL: %s\n", url_sanitized);
    return 0;
}

int main() {
    char url[MAX_URL_LEN];
    int url_len = 0;
    
    printf("Enter a URL: ");
    fgets(url, MAX_URL_LEN, stdin);
    url_len = strlen(url);
    
    if (url_len > MAX_URL_LEN) {
        fprintf(stderr, "URL is too long.\n");
        exit(1);
    }
    
    sanitizeURL(url, url_len);
    
    return 0;
}