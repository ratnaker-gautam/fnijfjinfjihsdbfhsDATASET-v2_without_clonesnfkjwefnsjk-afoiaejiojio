//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to sanitize the URL
char *sanitize_url(const char *url) {
    size_t length = strlen(url);
    char *sanitized = malloc(length * 3 + 1); // allocate enough space for encoding
    if (!sanitized) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    char *ptr = sanitized;
    for (size_t i = 0; i < length; ++i) {
        char c = url[i];
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            *ptr++ = c; // if the character is safe, keep it
        } else {
            // if an unsafe character, encode it
            ptr += sprintf(ptr, "%%%02X", (unsigned char)c);
        }
    }
    *ptr = '\0'; // null terminate the sanitized string

    return sanitized;
}

// Helper function to show a love letter to the user
void love_letter() {
    printf("Dearest User,\n\n");
    printf("In this vast world of digital connections, ");
    printf("sometimes our hearts, just like our URLs, need a little cleansing.\n");
    printf("Let us together embark on a journey to filter out the impure and embrace purity.\n");
    printf("May this program bring clarity to your desires, enclosing every web address ");
    printf("in the arms of love.\n\n");
    printf("With every character that passes through our tender function, ");
    printf("we hope to safeguard your intentions and allow them to flourish.\n\n");
    printf("With love,\nYour Trusty URL Sanitizer\n");
}

// Main function - the romantic rendezvous
int main() {
    love_letter(); // recite our love letter

    // Accompanying our user's passion with a URL to sanitize
    char url[1024];
    printf("Enter the URL you wish to sanitize: ");
    fgets(url, sizeof(url), stdin);
    
    // Remove newline character from fgets
    url[strcspn(url, "\n")] = '\0';

    // Let the magic happen as we pierce the veil of this URL
    char *sanitized_url = sanitize_url(url);

    // Reveal the enchanting, sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    // Free the allocated memory
    free(sanitized_url);
    
    // A sweet farewell message
    printf("Thank you for entrusting your URL to our delicate care. ");
    printf("May your digital adventures be ever fruitful!\n");

    return 0;
}