//Falcon2-11B DATASET v1.0 Category: URL Sanitizer ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void sanitize_url(char* url) {
    int i;
    char ch;
    
    // Remove leading/trailing whitespace
    url[strlen(url) - 1] = '\0'; // null terminate the string
    while (isspace(url[0])) {
        url++;
    }
    while (isspace(url[strlen(url) - 1])) {
        url[strlen(url) - 1] = '\0'; // null terminate the string
        url--;
    }
    
    // Remove extra whitespace between characters
    while (isspace(url[0])) {
        url++;
    }
    while (isspace(url[strlen(url) - 1])) {
        url[strlen(url) - 1] = '\0';
        url--;
    }
    
    // Remove leading '/' if present
    if (url[0] == '/') {
        url++;
    }
    
    // Remove 'www.' or 'http://' if present
    if (strncmp(url, "www.", 4) == 0) {
        url += 4;
    } else if (strncmp(url, "http://", 7) == 0) {
        url += 7;
    }
    
    // Remove '//' if present
    if (strncmp(url, "//", 2) == 0) {
        url += 2;
    }
    
    // Remove query parameters and fragment identifier if present
    i = 0;
    while (url[i]!= '?' && url[i]!= '#') {
        i++;
    }
    if (url[i] == '?') {
        url[i] = '\0';
        while (url[i]!= '\0') {
            i++;
            if (url[i] == '&') {
                url[i] = '\0';
                i++;
            }
        }
    } else if (url[i] == '#') {
        url[i] = '\0';
    }
    
    // Replace '%' with '%25'
    for (i = 0; i < strlen(url); i++) {
        ch = url[i];
        if (ch == '%') {
            url[i] = '%25';
        }
    }
    
    // Print sanitized URL
    printf("%s\n", url);
}

int main() {
    char url[] = "www.google.com/search?q=C%20programming";
    sanitize_url(url);
    return 0;
}