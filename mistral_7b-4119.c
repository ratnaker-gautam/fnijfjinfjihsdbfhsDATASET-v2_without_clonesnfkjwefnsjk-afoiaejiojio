//MISTRAL-7B DATASET v1.0 Category: URL Sanitizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <regex.h>

#define MAX_INPUT_SIZE 4096
#define MAX_ALLOWED_CHARS 128

typedef struct {
    char c;
    bool is_allowed;
} char_filter_t;

void init_char_filters(char_filter_t *filters) {
    int i;
    for (i = 0; i < MAX_ALLOWED_CHARS; ++i) {
        filters[i].c = (char) i;
        filters[i].is_allowed = true;
    }

    filters['?'].is_allowed = false;
    filters['/'] .is_allowed = false;
    filters['#'] .is_allowed = false;
    filters['&'] .is_allowed = false;
    filters['='] .is_allowed = false;
    filters['+'] .is_allowed = false;
}

bool is_allowed_char(char_filter_t *filters, char c) {
    int i;
    for (i = 0; i < MAX_ALLOWED_CHARS; ++i) {
        if (filters[i].c == c) {
            return filters[i].is_allowed;
        }
    }

    return false;
}

bool sanitize_string(const char *input, char_filter_t *filters, char *output, size_t output_size) {
    size_t i, j = 0;
    int filter_index;

    for (i = 0; i < strlen(input) && j < output_size - 1; ++i) {
        if (is_allowed_char(filters, input[i])) {
            output[j++] = input[i];
        }
    }

    output[j] = '\0';
    return i == strlen(input);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_url> <output_file>\n", argv[0]);
        return 1;
    }

    char_filter_t filters[MAX_ALLOWED_CHARS];
    init_char_filters(filters);

    char input_url[MAX_INPUT_SIZE];
    strcpy(input_url, argv[1]);

    char output_file[256];
    strcpy(output_file, argv[2]);

    char output[MAX_INPUT_SIZE];
    bool sanitized = sanitize_string(input_url, filters, output, sizeof(output));

    int output_file_fd = open(output_file, O_CREAT | O_TRUNC | O_WRONLY, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (output_file_fd < 0) {
        perror("Error opening output file");
        return 1;
    }

    if (sanitized) {
        write(output_file_fd, output, strlen(output));
        printf("URL successfully sanitized and saved to %s\n", output_file);
    } else {
        fprintf(stderr, "Error sanitizing URL: Input string is too long\n");
        close(output_file_fd);
        return 1;
    }

    close(output_file_fd);
    return 0;
}