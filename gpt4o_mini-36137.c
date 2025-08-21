//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 2048
#define ALLOWED_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="

void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;  // Index for sanitized URL

    for (int i = 0; input_url[i] != '\0' && j < MAX_URL_LEN - 1; i++) {
        if (strchr(ALLOWED_CHARS, input_url[i]) != NULL) {
            sanitized_url[j++] = input_url[i];
        } else {
            // If character is not allowed, we replace it with a placeholder
            snprintf(sanitized_url + j, 5, "%%%02X", (unsigned char)input_url[i]);
            j += 3; // 3 characters added for the %XX representation
        }
    }
    
    sanitized_url[j] = '\0';  // Null-terminate the string
}

void print_sanitized_url(const char *original_url) {
    char sanitized_url[MAX_URL_LEN];

    sanitize_url(original_url, sanitized_url);

    printf("Original URL: %s\n", original_url);
    printf("Sanitized URL: %s\n", sanitized_url);
}

void read_urls_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Unable to open file %s\n", filename);
        return;
    }

    char url[MAX_URL_LEN];
    while (fgets(url, sizeof(url), file) != NULL) {
        // Remove trailing newline if it exists
        size_t len = strlen(url);
        if (len > 0 && url[len - 1] == '\n') {
            url[len - 1] = '\0';
        }

        print_sanitized_url(url);
    }

    fclose(file);
}

void display_usage(const char *program_name) {
    printf("Usage: %s <filename>\n", program_name);
    printf("Reads URLs from a file and prints sanitized versions.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    read_urls_from_file(argv[1]);

    return EXIT_SUCCESS;
}