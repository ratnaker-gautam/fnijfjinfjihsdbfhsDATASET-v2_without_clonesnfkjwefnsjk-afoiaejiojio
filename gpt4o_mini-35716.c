//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;="

typedef enum {
    URL_SUCCESS,
    URL_TOO_LONG,
    URL_INVALID_CHAR,
} UrlValidationResult;

typedef struct {
    char *url;
    UrlValidationResult result;
} UrlEntry;

void sanitize_url(const char *input_url, char *sanitized_url) {
    size_t i = 0, j = 0;
    while (input_url[i] != '\0') {
        char current_char = input_url[i];
        if (strchr(ALLOWED_CHARS, current_char) != NULL) {
            sanitized_url[j++] = current_char;
        } else {
            snprintf(&sanitized_url[j], 4, "%%%02X", (unsigned char)current_char);
            j += 3; // Move ahead by 3 because we are adding three characters
        }
        i++;
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

UrlValidationResult validate_url(const char *url) {
    if (strlen(url) > MAX_URL_LENGTH) {
        return URL_TOO_LONG;
    }
    for (size_t i = 0; i < strlen(url); i++) {
        if (strchr(ALLOWED_CHARS, url[i]) == NULL) {
            return URL_INVALID_CHAR;
        }
    }
    return URL_SUCCESS;
}

void print_sanitized_url(const char *input_url) {
    char sanitized_url[MAX_URL_LENGTH * 3]; // Allow for percent encoding to increase size
    UrlValidationResult validation_result = validate_url(input_url);
    
    if (validation_result == URL_TOO_LONG) {
        printf("Error: URL exceeds maximum length of %d characters.\n", MAX_URL_LENGTH);
    } else if (validation_result == URL_INVALID_CHAR) {
        printf("Error: URL contains invalid characters.\n");
    } else {
        sanitize_url(input_url, sanitized_url);
        printf("Sanitized URL: %s\n", sanitized_url);
    }
}

void read_urls_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }
    
    char url[MAX_URL_LENGTH];
    while (fgets(url, sizeof(url), file)) {
        // Remove newline character if it's present
        url[strcspn(url, "\n")] = '\0';
        print_sanitized_url(url);
    }

    fclose(file);
}

void interactively_read_urls() {
    char url[MAX_URL_LENGTH];
    printf("Enter URLs to sanitize (type 'exit' to quit):\n");
    while (1) {
        printf("URL: ");
        fgets(url, sizeof(url), stdin);
        url[strcspn(url, "\n")] = '\0'; // Remove newline
        if (strcmp(url, "exit") == 0) {
            break;
        }
        print_sanitized_url(url);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        printf("Or run the program without arguments for interactive URL input.\n");
        interactively_read_urls();
        return 0;
    }

    read_urls_from_file(argv[1]);

    return 0;
}