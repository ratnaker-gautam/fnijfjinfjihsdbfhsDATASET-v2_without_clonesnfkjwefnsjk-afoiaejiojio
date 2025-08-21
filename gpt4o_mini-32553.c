//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define MAX_SANITIZED_LENGTH 32768

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_valid_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~');
}

void sanitize_url(const char *input, char *output) {
    const char *reserved_chars = ":/?#[]@!$&'()*+,;=";
    char *out_ptr = output;

    for (const char *ptr = input; *ptr; ptr++) {
        if (is_valid_char(*ptr)) {
            *out_ptr++ = *ptr; // Valid character, copy as-is
        } else if (strchr(reserved_chars, *ptr)) {
            *out_ptr++ = *ptr; // Reserved char, copy as-is
        } else {
            // Invalid character, encode as %xx
            out_ptr += sprintf(out_ptr, "%%%02X", (unsigned char)*ptr);
        }
    }
    *out_ptr = '\0'; // Null-terminate the sanitized output
}

int load_url(const char *filename, char *url) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return -1;
    }
    if (fgets(url, MAX_URL_LENGTH, file) == NULL) {
        fprintf(stderr, "Error: could not read URL from file %s\n", filename);
        fclose(file);
        return -1;
    }
    fclose(file);
    // Remove newline character if it exists
    url[strcspn(url, "\n")] = 0;
    return 0;
}

void save_sanitized_url(const char *filename, const char *sanitized_url) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file %s for writing\n", filename);
        return;
    }
    fprintf(file, "%s\n", sanitized_url);
    fclose(file);
}

void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <input_file> <output_file>\n", program_name);
    fprintf(stderr, "Sanitizes a URL read from <input_file> and writes to <output_file>.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_SANITIZED_LENGTH];

    if (load_url(argv[1], url) != 0) {
        return EXIT_FAILURE;
    }

    to_lowercase(url); // Lowercase the input URL
    sanitize_url(url, sanitized_url);

    printf("Original URL: %s\n", url);
    printf("Sanitized URL: %s\n", sanitized_url);

    save_sanitized_url(argv[2], sanitized_url);

    return EXIT_SUCCESS;
}