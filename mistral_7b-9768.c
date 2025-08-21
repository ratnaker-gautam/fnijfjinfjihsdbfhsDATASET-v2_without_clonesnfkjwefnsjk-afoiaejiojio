//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to allocate memory and copy string data
char *peaceful_strdup(const char *str) {
    size_t len = strlen(str) + 1;
    char *new_str = (char *) malloc(len);

    if (new_str == NULL) {
        fprintf(stderr, "Error: Could not allocate memory.\n");
        exit(EXIT_FAILURE);
    }

    peaceful_memcpy(new_str, str, len);
    return new_str;
}

// Function to copy memory peacefully
void peaceful_memcpy(void *dest, const void *src, size_t n) {
    if (dest == NULL || src == NULL) {
        fprintf(stderr, "Error: Invalid pointers.\n");
        exit(EXIT_FAILURE);
    }

    memmove(dest, src, n);
}

// Function to free memory peacefully
void peaceful_free(void *ptr) {
    if (ptr == NULL) {
        fprintf(stderr, "Error: Invalid pointer.\n");
        exit(EXIT_FAILURE);
    }

    free(ptr);
}

int main() {
    const char *message = "Hello, world!";
    char *copied_message;

    // Allocate memory and copy string data peacefully
    copied_message = peaceful_strdup(message);

    // Print original and copied strings
    printf("Original: %s\n", message);
    printf("Copied: %s\n", copied_message);

    // Free allocated memory peacefully
    peaceful_free(copied_message);

    return EXIT_SUCCESS;
}