//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void free_memory(char **fields, int count) {
    for (int i = 0; i < count; i++) {
        free(fields[i]);
    }
    free(fields);
}

char **parse_csv_line(const char *line, int *field_count) {
    char **fields = malloc(MAX_FIELDS * sizeof(char *));
    if (fields == NULL) {
        perror("Failed to allocate memory");
        return NULL;
    }
    
    char *line_copy = strdup(line);
    if (line_copy == NULL) {
        perror("Failed to duplicate line");
        free_memory(fields, 0);
        return NULL;
    }
    
    char *token = strtok(line_copy, ",");
    *field_count = 0;

    while (token != NULL && *field_count < MAX_FIELDS) {
        fields[*field_count] = strdup(token);
        if (fields[*field_count] == NULL) {
            perror("Failed to duplicate token");
            free_memory(fields, *field_count);
            free(line_copy);
            return NULL;
        }
        (*field_count)++;
        token = strtok(NULL, ",");
    }
    
    free(line_copy);
    return fields;
}

void print_parsed_csv(char **fields, int field_count) {
    for (int i = 0; i < field_count; i++) {
        printf("Field %d: %s\n", i + 1, fields[i]);
    }
}

void read_csv_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        int field_count = 0;
        char **fields = parse_csv_line(line, &field_count);
        
        if (fields != NULL) {
            print_parsed_csv(fields, field_count);
            free_memory(fields, field_count);
        }
    }

    if (ferror(file)) {
        perror("Error reading file");
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    read_csv_file(argv[1]);

    return EXIT_SUCCESS;
}