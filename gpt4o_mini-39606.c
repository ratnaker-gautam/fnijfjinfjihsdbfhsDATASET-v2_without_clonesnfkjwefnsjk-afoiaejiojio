//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

void love_letter(const char *input, char *sanitized) {
    char *p = sanitized;
    while (*input) {
        if (isalnum((unsigned char)*input) || 
            *input == '.' || *input == '-' || *input == '_' || 
            *input == '/' || *input == ':' || *input == '?' ||
            *input == '&' || *input == '=' || *input == '#') {
            *p++ = *input; // Only allow safe characters to the sanitized URL
        } else {
            // If an unsafe character is found, write a sweet note instead
            *p++ = '%';
            sprintf(p, "%02X", (unsigned char)*input);
            p += 2; // Move pointer ahead by 2 for the hex representation
        }
        input++;
    }
    *p = '\0'; // Null-terminating our romantic creation
}

void express_yourself(const char *url) {
    char sanitized[MAX_URL_LENGTH];
    printf("Original URL: %s\n", url);
    
    love_letter(url, sanitized);
    
    printf("Sanitized URL: %s\n", sanitized);
}

int main() {
    // A beautiful array of URLs to sanitize
    const char *urls[] = {
        "https://example.com/?name=John Doe&love=C*de&time=now",
        "http://my-unique-site.com/path/to/resource@collection!",
        "ftp://files.our-dreams.cz:21/upload?file=wish.txt#heartfelt",
        "https://www.example.com/space#love_interstellar=journey",
        "http://my-website.com/romantic&dream=eternal-lover*coffee",
        NULL // Sentinel to mark the end of the array
    };
    
    for (int i = 0; urls[i] != NULL; ++i) {
        express_yourself(urls[i]); // Embed our love in sanitized URLs
        printf("\n---\n");
    }

    return 0;
}