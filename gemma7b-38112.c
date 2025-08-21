//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: ultraprecise
#include <stdio.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 256

int main() {

    char buffer[MAX_BUFFER_SIZE] = "";
    size_t buffer_size = 0;

    // Get user input
    printf("Enter text: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Sanitize input
    buffer_size = remove_special_characters(buffer);
    buffer_size = normalize_whitespace(buffer, buffer_size);

    // Print sanitized text
    printf("Sanized text: %s", buffer);

    return 0;
}

int remove_special_characters(char *buffer) {
    size_t i = 0;
    size_t buffer_size = strlen(buffer);

    for (i = 0; i < buffer_size; i++) {
        if (!isalnum(buffer[i])) {
            buffer[i] = '\0';
        }
    }

    return strlen(buffer);
}

int normalize_whitespace(char *buffer, size_t buffer_size) {
    size_t i = 0;
    size_t j = 0;

    for (i = 0; i < buffer_size; i++) {
        if (isspace(buffer[i])) {
            buffer[j++] = ' ';
        } else {
            buffer[j++] = buffer[i];
        }
    }

    return j;
}