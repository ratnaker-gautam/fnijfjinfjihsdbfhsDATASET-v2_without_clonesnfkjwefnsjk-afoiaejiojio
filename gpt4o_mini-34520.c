//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    return (isalnum(c) || strchr("-._~:/?#[]@!$&'()*+,;=", c) != NULL);
}

// Function to sanitize the URL by removing invalid characters
void sanitize_url(const char *url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; url[i] != '\0' && i < MAX_URL_LENGTH; i++) {
        if (is_valid_url_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            // Replace invalid chars with a placeholder (e.g., '_')
            sanitized_url[j++] = '_';
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

// Function to print the sanitization process
void print_sanitization(const char *original_url, const char *sanitized_url) {
    printf("Original URL: %s\n", original_url);
    printf("Sanitized URL: %s\n", sanitized_url);
}

// Function to read URL from user
void read_url(char *url) {
    printf("Enter the URL (max %d characters): ", MAX_URL_LENGTH - 1);
    fgets(url, MAX_URL_LENGTH, stdin);
    // Remove newline character if present
    url[strcspn(url, "\n")] = 0;
}

// Function to save the sanitized URL to a file
void save_to_file(const char *filename, const char *sanitized_url) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Could not open file for writing");
        return;
    }
    fprintf(file, "%s\n", sanitized_url);
    fclose(file);
    printf("Sanitized URL saved to %s\n", filename);
}

int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    // Step 1: Read the URL from user input
    read_url(url);

    // Step 2: Sanitize the URL by removing invalid characters
    sanitize_url(url, sanitized_url);

    // Step 3: Output the results
    print_sanitization(url, sanitized_url);

    // Step 4: Save the sanitized URL to a text file
    save_to_file("sanitized_url.txt", sanitized_url);

    return 0;
}