//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define MAX_URLS 100
#define VALID_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;="

void sanitize_url(const char *url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; url[i] != '\0' && i < MAX_URL_LENGTH; i++) {
        if (strchr(VALID_CHARACTERS, url[i]) != NULL) {
            sanitized_url[j++] = url[i];
        } else {
            // Convert invalid characters to '%xx' format
            j += snprintf(sanitized_url + j, MAX_URL_LENGTH - j, "%%%02x", (unsigned char)url[i]);
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

void read_urls(const char *filename, char urls[MAX_URLS][MAX_URL_LENGTH], int *url_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }
    
    *url_count = 0;
    while (*url_count < MAX_URLS && fgets(urls[*url_count], MAX_URL_LENGTH, file)) {
        urls[*url_count][strcspn(urls[*url_count], "\n")] = 0; // Remove newline character
        (*url_count)++;
    }

    fclose(file);
}

void write_sanitized_urls(const char *filename, char sanitized_urls[MAX_URLS][MAX_URL_LENGTH], int url_count) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < url_count; i++) {
        fprintf(file, "%s\n", sanitized_urls[i]);
    }

    fclose(file);
}

void sanitize_urls(char urls[MAX_URLS][MAX_URL_LENGTH], int url_count, char sanitized_urls[MAX_URLS][MAX_URL_LENGTH]) {
    for (int i = 0; i < url_count; i++) {
        sanitize_url(urls[i], sanitized_urls[i]);
    }
}

int main() {
    char urls[MAX_URLS][MAX_URL_LENGTH];
    char sanitized_urls[MAX_URLS][MAX_URL_LENGTH];
    int url_count = 0;

    const char *input_file = "urls.txt";
    const char *output_file = "sanitized_urls.txt";

    read_urls(input_file, urls, &url_count);
    sanitize_urls(urls, url_count, sanitized_urls);
    write_sanitized_urls(output_file, sanitized_urls, url_count);

    printf("Sanitized URLs have been written to %s\n", output_file);

    return 0;
}