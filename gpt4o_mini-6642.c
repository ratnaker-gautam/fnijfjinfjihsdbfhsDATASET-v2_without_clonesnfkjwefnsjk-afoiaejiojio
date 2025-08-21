//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define MAX_LINES 50

typedef struct {
    char lines[MAX_LINES][MAX_LENGTH];
    int count;
} SourceCode;

void initialize_source(SourceCode *src) {
    src->count = 0;
}

void add_line(SourceCode *src, const char *line) {
    if (src->count < MAX_LINES) {
        strncpy(src->lines[src->count], line, MAX_LENGTH - 1);
        src->lines[src->count][MAX_LENGTH - 1] = '\0';
        src->count++;
    }
}

void display_source(const SourceCode *src) {
    for (int i = 0; i < src->count; i++) {
        printf("%d: %s\n", i + 1, src->lines[i]);
    }
}

int is_valid_identifier(const char *str) {
    if (!str[0] || (!isalpha(str[0]) && str[0] != '_')) return 0;
    for (int i = 1; str[i]; i++) {
        if (!isalnum(str[i]) && str[i] != '_') return 0;
    }
    return 1;
}

int is_valid_number(const char *str) {
    char *endptr;
    strtol(str, &endptr, 10);
    return *endptr == '\0' || *endptr == '\n';
}

void parse_source(const SourceCode *src) {
    printf("Parsing source code...\n");
    for (int i = 0; i < src->count; i++) {
        char *line = src->lines[i];
        char *token = strtok(line, " ");
        while (token) {
            if (is_valid_identifier(token)) {
                printf("Found identifier: %s\n", token);
            } else if (is_valid_number(token)) {
                printf("Found number: %s\n", token);
            } else {
                printf("Invalid token: %s\n", token);
            }
            token = strtok(NULL, " ");
        }
    }
}

int main() {
    SourceCode src;
    initialize_source(&src);

    printf("Enter your C code (type 'END' to finish):\n");
    while (src.count < MAX_LINES) {
        char buffer[MAX_LENGTH];
        fgets(buffer, sizeof(buffer), stdin);
        if (strncmp(buffer, "END", 3) == 0) {
            break;
        }
        add_line(&src, buffer);
    }

    display_source(&src);
    parse_source(&src);

    return 0;
}