//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// A love letter to the URL sanitizer
void writeLoveLetter() {
    printf("Oh, my dear URL, pure and beautiful,\n"
           "Your elegance shines like a star in the night,\n"
           "But, alas, you may carry the burden of chaos,\n"
           "Let me cleanse you, to make everything right.\n\n");
}

// Function to check if a character is safe in a URL
int isSafeChar(char ch) {
    // Safe characters defined by RFC 3986
    return (isalnum(ch) || ch == '-' || ch == '_' ||
            ch == '.' || ch == '~' || ch == ':' ||
            ch == '/' || ch == '?' || ch == '#' || 
            ch == '[' || ch == ']' || ch == '@' ||
            ch == '!' || ch == '$' || ch == '&' ||
            ch == '\'' || ch == '(' || ch == ')' ||
            ch == '*' || ch == '+' || ch == ',' ||
            ch == ';' || ch == '=');
}

// Function to sanitize the URL
void sanitizeURL(const char *input, char *output) {
    char *ptr = output;
    while (*input) {
        if (isSafeChar(*input)) {
            *ptr++ = *input; // Copy safe character
        } else {
            // Replace unsafe character with '%' and hex value
            ptr += sprintf(ptr, "%%%02X", (unsigned char)*input);
        }
        input++;
    }
    *ptr = '\0'; // Null-terminate the sanitized string
}

// Function to read a URL from the user
void readURL(char *url, int size) {
    printf("My love, please whisper your URL to me: ");
    fgets(url, size, stdin);
    url[strcspn(url, "\n")] = 0; // Remove newline character
}

int main() {
    // Declare romance-laden strings for inputs and outputs
    char inputURL[512];
    char sanitizedURL[1024];

    writeLoveLetter(); // A poetic introduction
    readURL(inputURL, sizeof(inputURL)); // Gather the vulnerable URL

    // Gently sanitize the URL to protect its very essence
    sanitizeURL(inputURL, sanitizedURL);

    // Display the transformed URL, a flower blooming in the light of safety
    printf("\nOh, the beauty of a sanitized URL:\n");
    printf("%s\n", sanitizedURL);

    // A tender farewell, for love is in the air, and in the code
    printf("\nFarewell, dear URL, be safe on your journey! ❤️\n");
    return 0;
}