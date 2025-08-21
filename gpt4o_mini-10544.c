//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function to read a line from the CSV file and split it into fields
int parse_csv_line(char *line, char **fields) {
    int field_count = 0;
    char *token = strtok(line, ",");
    
    while (token != NULL && field_count < MAX_FIELDS) {
        fields[field_count] = token;
        field_count++;
        token = strtok(NULL, ",");
    }
    return field_count;
}

// Function to print the CSV fields
void print_csv_fields(char **fields, int field_count) {
    for (int i = 0; i < field_count; i++) {
        printf("Field %d: %s\n", i + 1, fields[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];
    int line_number = 0;

    // Read the CSV file line by line
    while (fgets(line, sizeof(line), file)) {
        line_number++;
        // Remove newline character from the line if present
        line[strcspn(line, "\n")] = 0;

        int field_count = parse_csv_line(line, fields);
        printf("Line %d:\n", line_number);
        print_csv_fields(fields, field_count);
        printf("\n");
    }

    fclose(file);
    return EXIT_SUCCESS;
}