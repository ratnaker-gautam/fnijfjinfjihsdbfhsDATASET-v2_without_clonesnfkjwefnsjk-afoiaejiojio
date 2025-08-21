//MISTRAL-7B DATASET v1.0 Category: URL Sanitizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_LENGTH 1024

void print_usage() {
    printf("Usage: url_sanitizer input_url output_file\n");
    exit(EXIT_FAILURE);
}

bool is_alnum(char c) {
    return (isalpha(c) || isdigit(c) || c == '_' || c == '+');
}

bool is_hex(char c) {
    return (isdigit(c) || (isalpha(c) && (tolower(c) >= 'a' && tolower(c) <= 'f')));
}

void sanitize_query_string(char *query_string, char *sanitized_query_string, int query_string_length) {
    int i = 0, j = 0;

    for (; i < query_string_length; ++i) {
        if (query_string[i] == '&') {
            query_string[i] = '=';
            sanitized_query_string[j++] = '&';
            continue;
        }

        if (query_string[i] == '=') {
            continue;
        }

        if (is_alnum(query_string[i]) || query_string[i] == '.' || query_string[i] == '-' || query_string[i] == '_' || is_hex(query_string[i])) {
            sanitized_query_string[j++] = query_string[i];
        }
    }

    sanitized_query_string[j] = '\0';
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage();
    }

    char input_url[MAX_LENGTH] = "";
    strncpy(input_url, argv[1], MAX_LENGTH - 1);
    input_url[MAX_LENGTH - 1] = '\0';

    char output_file[MAX_LENGTH] = "";
    strncpy(output_file, argv[2], MAX_LENGTH - 1);
    output_file[MAX_LENGTH - 1] = '\0';

    // Parse URL
    char host[MAX_LENGTH], path[MAX_LENGTH], query_string[MAX_LENGTH];
    sscanf(input_url, "http://%[^/]%s%s", host, path, query_string);

    // Sanitize query string
    char sanitized_query_string[MAX_LENGTH];
    int query_string_length = strlen(query_string);
    sanitize_query_string(query_string, sanitized_query_string, query_string_length);

    // Construct output URL
    char output_url[MAX_LENGTH];
    snprintf(output_url, MAX_LENGTH, "%s%s?%s", host, path, sanitized_query_string);

    // Print output URL to file
    FILE *output_file_ptr = fopen(output_file, "w");
    if (output_file_ptr == NULL) {
        perror("Error opening output file");
        exit(EXIT_FAILURE);
    }

    fprintf(output_file_ptr, "%s\n", output_url);
    fclose(output_file_ptr);

    printf("Sanitized URL: %s\n", output_url);

    return EXIT_SUCCESS;
}