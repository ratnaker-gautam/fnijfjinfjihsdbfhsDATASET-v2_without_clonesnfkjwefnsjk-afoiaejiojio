//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

typedef struct {
    char *line;
    int line_number;
} SourceLine;

typedef struct {
    SourceLine lines[MAX_LINES];
    int count;
} SourceCode;

void initialize_source_code(SourceCode *src) {
    src->count = 0;
    for(int i = 0; i < MAX_LINES; i++) {
        src->lines[i].line = NULL;
        src->lines[i].line_number = 0;
    }
}

void load_source_code(SourceCode *src, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Cannot open file");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_LENGTH];
    while (fgets(buffer, MAX_LENGTH, file) != NULL) {
        if (src->count >= MAX_LINES) {
            fprintf(stderr, "Maximum lines exceeded\n");
            break;
        }
        src->lines[src->count].line = strdup(buffer);
        src->lines[src->count].line_number = src->count + 1;
        src->count++;
    }

    fclose(file);
}

void clean_source_code(SourceCode *src) {
    for (int i = 0; i < src->count; i++) {
        free(src->lines[i].line);
    }
}

void print_source_code(const SourceCode *src) {
    for (int i = 0; i < src->count; i++) {
        printf("%d: %s", src->lines[i].line_number, src->lines[i].line);
    }
}

void parse_source_code(const SourceCode *src) {
    printf("Parsing source code...\n");
    
    for (int i = 0; i < src->count; i++) {
        char *line = src->lines[i].line;
        if (strstr(line, "for") || strstr(line, "while") || strstr(line, "if")) {
            printf("Found control structure in line %d: %s", src->lines[i].line_number, line);
        }
    }
}

void save_parsed_output(const SourceCode *src, const char *output_filename) {
    FILE *file = fopen(output_filename, "w");
    if (file == NULL) {
        perror("Cannot open output file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "Parsed Output:\n");
    for (int i = 0; i < src->count; i++) {
        char *line = src->lines[i].line;
        if (strstr(line, "for") || strstr(line, "while") || strstr(line, "if")) {
            fprintf(file, "Line %d: %s", src->lines[i].line_number, line);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    SourceCode src;
    initialize_source_code(&src);
    load_source_code(&src, argv[1]);
    print_source_code(&src);
    parse_source_code(&src);
    save_parsed_output(&src, argv[2]);
    clean_source_code(&src);

    return EXIT_SUCCESS;
}