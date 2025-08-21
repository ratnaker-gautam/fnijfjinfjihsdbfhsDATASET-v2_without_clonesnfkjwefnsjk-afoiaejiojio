//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SAFE_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_.~"

void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;

    for (int i = 0; input_url[i] != '\0' && j < MAX_URL_LENGTH - 1; ++i) {
        if (strchr(SAFE_CHARACTERS, input_url[i]) != NULL) {
            sanitized_url[j++] = input_url[i];
        } else {
            // Encode unsafe characters
            j += sprintf(&sanitized_url[j], "%%%02X", (unsigned char)input_url[i]);
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

void print_post_apocalyptic_message() {
    printf("In a world ravaged by chaos, where URLs are the remnants of lost connectivity...\n");
    printf("Only the pure and safe can survive the wasteland of the internet.\n");
    printf("Let us embark on a quest to sanitize URLs from the wreckage...\n");
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    print_post_apocalyptic_message();

    printf("Enter the URL to be sanitized: ");
    fgets(input_url, sizeof(input_url), stdin);

    // Strip newline character from fgets
    input_url[strcspn(input_url, "\n")] = 0;

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);

    printf("Sanitized URL: %s\n", sanitized_url);

    // The code drips with the remnants of civilization,
    // much like the past echoes in this turned world.
    
    // Dissolve into the dim lights of cyberspace,
    // while the world around lies in decay.
    
    return 0;
}