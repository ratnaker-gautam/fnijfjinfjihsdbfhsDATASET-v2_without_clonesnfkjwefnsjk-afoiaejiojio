//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define MAX_LINE_LENGTH 256

// Function to check if a character is allowed in a safe URL
int is_safe_character(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
            c == ':' || c == '/' || c == '?' || c == '#' || c == '[' ||
            c == ']' || c == '@' || c == '!' || c == '$' || c == '&' ||
            c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' ||
            c == ',' || c == ';' || c == '=');
}

// Function to sanitize a URL
void sanitize_url(const char *url, char *sanitized_url) {
    int index = 0;
    for (int i = 0; url[i] != '\0' && index < MAX_URL_LENGTH - 1; i++) {
        if (is_safe_character(url[i])) {
            sanitized_url[index++] = url[i];
        } else {
            snprintf(sanitized_url + index, 4, "%%%02X", (unsigned char)url[i]); // Encode unsafe characters
            index += 3; // since we added 3 characters
        }
    }
    sanitized_url[index] = '\0'; // Null-terminate the sanitized string
}

// Function to read URLs from a file and sanitize them
void sanitize_urls_from_file(const char *input_file, const char *output_file) {
    FILE *infile = fopen(input_file, "r");
    if (!infile) {
        perror("Unable to open input file");
        exit(EXIT_FAILURE);
    }

    FILE *outfile = fopen(output_file, "w");
    if (!outfile) {
        perror("Unable to open output file");
        fclose(infile);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    while (fgets(line, sizeof(line), infile)) {
        // Trim newline characters from the input line
        line[strcspn(line, "\n")] = 0;

        sanitize_url(line, sanitized_url); // Sanitizing the URL
        fprintf(outfile, "%s\n", sanitized_url); // Writing the sanitized URL to output file
    }

    fclose(infile);
    fclose(outfile);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];

    sanitize_urls_from_file(input_file, output_file);
    printf("Sanitization complete. Check the output file: %s\n", output_file);

    return EXIT_SUCCESS;
}