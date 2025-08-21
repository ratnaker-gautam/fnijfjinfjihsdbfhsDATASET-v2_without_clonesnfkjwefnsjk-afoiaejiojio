//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_SIZE 2048

int main() {
    char input_url[MAX_URL_SIZE];
    char sanitized_url[MAX_URL_SIZE];
    
    printf("Enter a URL to sanitize: ");
    fgets(input_url, MAX_URL_SIZE, stdin);
    
    // Remove leading/trailing whitespaces
    input_url[strcspn(input_url, "\n")] = '\0';
    input_url[strspn(input_url, " ")] = '\0';
    
    // Check if URL is valid
    if (strlen(input_url) == 0) {
        printf("Error: Empty URL\n");
        return 1;
    }
    
    // Sanitize URL
    char *url_ptr = input_url;
    char *sanitized_ptr = sanitized_url;
    while (*url_ptr!= '\0') {
        if (isalpha(*url_ptr) || isdigit(*url_ptr) || *url_ptr == '-') {
            *sanitized_ptr++ = *url_ptr++;
        } else if (*url_ptr == '.') {
            *sanitized_ptr++ = *url_ptr++;
        } else if (*url_ptr == '/') {
            *sanitized_ptr++ = *url_ptr++;
        } else if (*url_ptr == '?') {
            *sanitized_ptr++ = *url_ptr++;
            while (*url_ptr!= '&' && *url_ptr!= '?' && *url_ptr!= '\0') {
                if (isalpha(*url_ptr) || isdigit(*url_ptr) || *url_ptr == '-') {
                    *sanitized_ptr++ = *url_ptr++;
                } else if (*url_ptr == '.' && *(url_ptr + 1) == '.') {
                    // Skip '..' to prevent directory traversal attacks
                    url_ptr += 2;
                } else {
                    break;
                }
            }
        } else {
            // Skip invalid characters
            url_ptr++;
        }
    }
    *sanitized_ptr = '\0';
    
    // Print sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);
    
    return 0;
}