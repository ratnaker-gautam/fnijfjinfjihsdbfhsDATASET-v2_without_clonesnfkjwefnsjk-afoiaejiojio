//Code Llama-13B DATASET v1.0 Category: URL Sanitizer ; Style: Claude Shannon
/*
 * URL Sanitizer
 *
 * Input: A URL string
 * Output: The sanitized URL string
 *
 * The program takes a URL string as input, and outputs a sanitized URL string.
 * The sanitized URL string has the following properties:
 * - It only contains alphanumeric characters, dashes, underscores, periods, and forward slashes.
 * - It does not contain any spaces or other whitespace characters.
 * - It does not contain any special characters or reserved words.
 * - It is in lowercase.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to sanitize a URL
char* sanitize_url(char* url) {
    // Create a new string to hold the sanitized URL
    char* sanitized_url = malloc(strlen(url) + 1);
    sanitized_url[0] = '\0';

    // Iterate through the original URL and copy each character to the new string
    // while replacing any invalid characters with dashes
    for (int i = 0; url[i] != '\0'; i++) {
        if (isalnum(url[i]) || url[i] == '-' || url[i] == '_' || url[i] == '.' || url[i] == '/') {
            sanitized_url[strlen(sanitized_url)] = tolower(url[i]);
        } else {
            sanitized_url[strlen(sanitized_url)] = '-';
        }
    }

    // Return the sanitized URL
    return sanitized_url;
}

int main() {
    // Test the sanitize_url function with a few examples
    char* url1 = "https://www.example.com/path/to/resource?query=param";
    char* url2 = "http://www.example.com/path/to/resource#anchor";
    char* url3 = "https://www.example.com/path/to/resource?query=param&anchor=#anchor";

    printf("Sanitized URL 1: %s\n", sanitize_url(url1));
    printf("Sanitized URL 2: %s\n", sanitize_url(url2));
    printf("Sanitized URL 3: %s\n", sanitize_url(url3));

    return 0;
}