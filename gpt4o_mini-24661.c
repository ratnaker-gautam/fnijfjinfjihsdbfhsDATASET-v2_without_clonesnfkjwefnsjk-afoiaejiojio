//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048
#define ALPHANUMERIC_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_."

// Function declarations
bool is_valid_char(char c);
void sanitize_url(const char *url, char *sanitized_url);
void process_file(const char *file_name);
void write_sanitized_url(const char *original_url, const char *sanitized_url, FILE *output_file);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    process_file(argv[1]);
    return EXIT_SUCCESS;
}

// Function to check if a character is valid in a URL
bool is_valid_char(char c) {
    return strchr(ALPHANUMERIC_CHARS, c) != NULL || c == '%' || c == '/' || c == ':';
}

// Function to sanitize URLs
void sanitize_url(const char *url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; url[i] != '\0' && i < MAX_URL_LENGTH; i++) {
        if (is_valid_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            snprintf(&sanitized_url[j], 4, "%%%02X", (unsigned char)url[i]);
            j += 3; // Each encoded character takes 3 slots
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

// Function to process input from a file
void process_file(const char *file_name) {
    FILE *input_file = fopen(file_name, "r");
    if (!input_file) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    FILE *output_file = fopen("sanitized_urls.txt", "w");
    if (!output_file) {
        perror("Error opening output file");
        fclose(input_file);
        exit(EXIT_FAILURE);
    }

    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Potentially larger due to encoding
    while (fgets(url, sizeof(url), input_file)) {
        url[strcspn(url, "\n")] = 0; // Remove the newline character
        sanitize_url(url, sanitized_url);
        write_sanitized_url(url, sanitized_url, output_file);
    }

    fclose(input_file);
    fclose(output_file);
}

// Function to write the sanitized URL into the output file
void write_sanitized_url(const char *original_url, const char *sanitized_url, FILE *output_file) {
    fprintf(output_file, "Original: %s\nSanitized: %s\n\n", original_url, sanitized_url);
}