//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 64

void parseCSVLine(char *line, char **fields, int *field_count) {
    char *token;
    *field_count = 0;

    // Get the first token
    token = strtok(line, ",");
    
    // Walk through the other tokens
    while (token != NULL && *field_count < MAX_FIELDS) {
        fields[(*field_count)++] = token;
        token = strtok(NULL, ",");
    }
}

void printCSVData(char **fields, int field_count) {
    for (int i = 0; i < field_count; i++) {
        printf("Field %d: %s\n", i + 1, fields[i]);
    }
    printf("\n");
}

void readCSVFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];
    int field_count;

    // Read each line from the CSV file
    while (fgets(line, sizeof(line), file)) {
        // Remove newline character from the end of the line
        line[strcspn(line, "\n")] = 0;

        // Parse the line into fields
        parseCSVLine(line, fields, &field_count);

        // Print the fields
        printCSVData(fields, field_count);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    readCSVFile(filename);

    return EXIT_SUCCESS;
}