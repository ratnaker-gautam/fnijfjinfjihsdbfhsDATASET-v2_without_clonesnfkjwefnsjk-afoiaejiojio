//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function declarations
void read_csv(FILE *file);
void parse_line(char *line, int field_count);
void print_fields(char **fields, int field_count);
void free_fields(char **fields, int field_count);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    read_csv(file);
    fclose(file);

    return EXIT_SUCCESS;
}

void read_csv(FILE *file) {
    char line[MAX_LINE_LENGTH];
    if (fgets(line, sizeof(line), file) != NULL) {
        // Read and process the line recursively
        parse_line(line, 0);
        read_csv(file); // Recursive call for the next line
    }
}

void parse_line(char *line, int field_count) {
    char *fields[MAX_FIELDS];
    char *token = strtok(line, ",\n");
    
    while (token != NULL && field_count < MAX_FIELDS) {
        fields[field_count] = strdup(token);
        field_count++;
        token = strtok(NULL, ",\n");
    }

    print_fields(fields, field_count);
    free_fields(fields, field_count);
}

void print_fields(char **fields, int field_count) {
    printf("Parsed fields:\n");
    for (int i = 0; i < field_count; i++) {
        printf("Field %d: %s\n", i + 1, fields[i]);
    }
    printf("\n");
}

void free_fields(char **fields, int field_count) {
    for (int i = 0; i < field_count; i++) {
        free(fields[i]);
    }
}