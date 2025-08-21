//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 2048
#define MAX_URLS 100

// Function to check URL against a list of trusted domains
int is_trusted_domain(const char *url) {
    const char *trusted_domains[] = {
        "example.com",
        "trustedsite.org",
        "mywebsite.net"
    };
    for (int i = 0; i < 3; i++) {
        if (strstr(url, trusted_domains[i]) != NULL) {
            return 1; // Trust this URL
        }
    }
    return 0; // Not trusted
}

// Function to read URLs from a file
int read_urls(const char *filename, char urls[MAX_URLS][MAX_URL_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return -1;
    }
    int count = 0;
    while (count < MAX_URLS && fgets(urls[count], MAX_URL_LENGTH, file)) {
        // Remove newline character
        urls[count][strcspn(urls[count], "\n")] = 0;
        count++;
    }
    fclose(file);
    return count;
}

// Function to analyze URLs
void analyze_urls(char urls[MAX_URLS][MAX_URL_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        if (is_trusted_domain(urls[i])) {
            printf("Trusted URL: %s\n", urls[i]);
        } else {
            printf("Warning: Untrusted URL! %s\n", urls[i]);
        }
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_with_urls>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char urls[MAX_URLS][MAX_URL_LENGTH];
    int url_count = read_urls(argv[1], urls);
    if (url_count < 0) {
        return EXIT_FAILURE;
    }

    analyze_urls(urls, url_count);
    return EXIT_SUCCESS;
}