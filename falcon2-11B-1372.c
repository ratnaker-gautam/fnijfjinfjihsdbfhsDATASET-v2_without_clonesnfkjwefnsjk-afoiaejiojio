//Falcon2-11B DATASET v1.0 Category: URL Sanitizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// Function to sanitize URL
void sanitizeURL(char* url)
{
    int i;
    int len = strlen(url);
    int start = 0;
    int end = len;
    
    // Start sanitizing from the beginning of the URL
    while (start < len) {
        if (isalnum(url[start])) {
            // Found a valid character, move forward
            start++;
        } else {
            // Found an invalid character, move to the end
            end = start;
        }
    }
    
    // Sanitize the URL by removing the invalid characters
    int j = 0;
    while (end < len) {
        if (isalnum(url[end])) {
            // Found a valid character, move forward
            end++;
        } else {
            // Found an invalid character, remove it
            url[j] = '\0';
            j++;
            end++;
        }
    }
    
    // Append the remaining characters to the URL
    strncat(url, &url[j], end - j);
}

// Main function
int main()
{
    char url[1000];
    printf("Enter a URL: ");
    fgets(url, sizeof(url), stdin);
    
    // Sanitize the URL
    sanitizeURL(url);
    
    // Print the sanitized URL
    printf("Sanitized URL: %s\n", url);
    
    return 0;
}