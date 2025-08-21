//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// A tale of the URL Sanitizer
#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH MAX_URL_LENGTH

// Function to display the URL as love's breath
void display(const char *msg, const char *url) {
    printf("%s: %s\n", msg, url);
}

// A serene function that returns true if the given character is safe
int is_safe(char c) {
    return isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == ':' || c == '/' || c == '?'
           || c == '&' || c == '=' || c == '#' || c == '%';
}

// A noble function that dances through the URL, collecting its safe essence
void sanitize_url(const char *input, char *output) {
    size_t j = 0;

    for (size_t i = 0; input[i] != '\0' && j < SANITIZED_URL_LENGTH - 1; ++i) {
        if (is_safe(input[i])) {
            output[j++] = input[i];
        } else {
            // A tempting character, transformed into escape's magic
            sprintf(&output[j], "%%%02X", (unsigned char)input[i]);
            j += 3; // Move past the transformed character
        }
    }
    output[j] = '\0'; // End the string with love
}

// Our star-crossed lovers in the form of a URI Sanity Keeper
int main() {
    char *input_url = NULL;
    char sanitized_url[SANITIZED_URL_LENGTH];
    
    // A gentle allocation of memory for the lover's words
    input_url = (char *)malloc(MAX_URL_LENGTH);
    if (input_url == NULL) {
        fprintf(stderr, "Alas, memory allocation failed! A plague o' both your houses!\n");
        return 1;
    }

    // The moonlit call for the user to share their heart’s URL
    printf("Enter the URL to be sanitized, O gentle user:\n");
    fgets(input_url, MAX_URL_LENGTH, stdin);
    
    // The endearing embrace of the newline
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0'; // Remove the delightful newline
    }

    // The act of washing the URL clean
    sanitize_url(input_url, sanitized_url);

    // Display the transformed beauty of the URL
    display("Sanitized URL is", sanitized_url);

    // A departure to end the tragedy, releasing the stage
    free(input_url);
    return 0;
}