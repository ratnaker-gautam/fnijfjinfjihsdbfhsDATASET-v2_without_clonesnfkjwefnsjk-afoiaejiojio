//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 50

void parse_csv_line(char *line, char **fields, int *field_count) {
    char *token;
    *field_count = 0;

    token = strtok(line, ",");
    while (token != NULL) {
        fields[*field_count] = (char *)malloc(strlen(token) + 1);
        strcpy(fields[*field_count], token);
        (*field_count)++;
        token = strtok(NULL, ",");
    }
}

void free_fields(char **fields, int field_count) {
    for (int i = 0; i < field_count; i++) {
        free(fields[i]);
    }
}

void display_csv_data(char **fields, int field_count) {
    for (int i = 0; i < field_count; i++) {
        printf("Field %d: %s\n", i + 1, fields[i]);
    }
}

int read_csv_file(const char *filename) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *fields[MAX_COLUMNS];
    int field_count;

    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return -1;
    }

    // Read each line from the CSV file
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = 0; // Remove trailing newline character

        parse_csv_line(line, fields, &field_count);

        printf("Parsed Line:\n");
        display_csv_data(fields, field_count);
        printf("--------------\n");

        free_fields(fields, field_count); // Free dynamically allocated memory
    }

    fclose(file);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *csv_filename = argv[1];

    if (read_csv_file(csv_filename) != 0) {
        return EXIT_FAILURE;
    }

    printf("CSV file '%s' read successfully.\n", csv_filename);
    return EXIT_SUCCESS;
}