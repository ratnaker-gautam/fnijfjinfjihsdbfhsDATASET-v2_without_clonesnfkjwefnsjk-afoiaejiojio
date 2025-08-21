//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void free_memory(char **lines, int line_count) {
    for (int i = 0; i < line_count; i++) {
        free(lines[i]);
    }
    free(lines);
}

char **read_csv(const char *filename, int *line_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return NULL;
    }

    char **lines = malloc(MAX_FIELDS * sizeof(char *));
    if (lines == NULL) {
        perror("Memory allocation error");
        fclose(file);
        return NULL;
    }

    char line[MAX_LINE_LENGTH];
    *line_count = 0;

    while (fgets(line, sizeof(line), file)) {
        lines[*line_count] = malloc(strlen(line) + 1);
        if (lines[*line_count] == NULL) {
            perror("Memory allocation error");
            free_memory(lines, *line_count);
            fclose(file);
            return NULL;
        }
        strcpy(lines[*line_count], line);
        (*line_count)++;
    }

    fclose(file);
    return lines;
}

char **split_line(const char *line, int *field_count) {
    char *line_copy = strdup(line);
    if (line_copy == NULL) {
        perror("Memory allocation error");
        return NULL;
    }

    char **fields = malloc(MAX_FIELDS * sizeof(char *));
    if (fields == NULL) {
        perror("Memory allocation error");
        free(line_copy);
        return NULL;
    }

    char *field = strtok(line_copy, ",");
    *field_count = 0;

    while (field != NULL) {
        fields[*field_count] = strdup(field);
        if (fields[*field_count] == NULL) {
            perror("Memory allocation error");
            free_memory(fields, *field_count);
            free(line_copy);
            return NULL;
        }
        (*field_count)++;
        field = strtok(NULL, ",");
    }

    free(line_copy);
    return fields;
}

void print_csv(char **lines, int line_count) {
    for (int i = 0; i < line_count; i++) {
        int field_count;
        char **fields = split_line(lines[i], &field_count);
        if (fields != NULL) {
            for (int j = 0; j < field_count; j++) {
                printf("Field %d: %s", j + 1, fields[j]);
                free(fields[j]); // Free each field after printing
            }
            free(fields); // Free fields array after processing line
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int line_count;
    char **lines = read_csv(argv[1], &line_count);
    if (lines == NULL) {
        return EXIT_FAILURE;
    }

    print_csv(lines, line_count);
    free_memory(lines, line_count);

    return EXIT_SUCCESS;
}