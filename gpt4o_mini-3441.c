//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 2048

void sanitize_character(char *buffer, const char *original) {
    while (*original) {
        // Check if the character is valid
        if (isalnum((unsigned char)*original) || 
            strchr("-_.~", *original)) {
            *buffer++ = *original;
        } else {
            // Convert unsafe characters to hexadecimal encoded format
            buffer += sprintf(buffer, "%%%02X", (unsigned char)*original);
        }
        original++;
    }
    *buffer = '\0'; // Null-terminate the buffer
}

char *sanitize_url(const char *url) {
    char *sanitized_url = (char *)malloc(MAX_LEN);
    if (sanitized_url == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }

    sanitize_character(sanitized_url, url);
    return sanitized_url;
}

void read_urls(char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    char url[MAX_LEN];
    while (fgets(url, MAX_LEN, file) != NULL) {
        // Remove newline character from the end if it's present
        url[strcspn(url, "\n")] = 0; 
        char *sanitized_url = sanitize_url(url);
        if (sanitized_url) {
            printf("Original URL: %s\n", url);
            printf("Sanitized URL: %s\n\n", sanitized_url);
            free(sanitized_url);
        }
    }
    fclose(file);
}

void process_urls(const char *filename) {
    printf("Processing URLs from file: %s\n", filename);
    read_urls(filename);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    process_urls(argv[1]);
    return EXIT_SUCCESS;
}