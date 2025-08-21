//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 256
#define MAX_FIELDS 100

// Function to split a CSV line into fields
int split_csv_line(char *line, char fields[MAX_FIELDS][MAX_FIELD_LENGTH]) {
    int field_count = 0;
    char *token = strtok(line, ",");

    while (token != NULL) {
        strncpy(fields[field_count], token, MAX_FIELD_LENGTH);
        fields[field_count][MAX_FIELD_LENGTH - 1] = '\0'; // Ensure null termination
        field_count++;
        token = strtok(NULL, ",");
        if (field_count >= MAX_FIELDS) {
            break;  // Avoid buffer overflow
        }
    }
    return field_count;
}

// Function to read the CSV file and print its contents
void read_csv_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    char fields[MAX_FIELDS][MAX_FIELD_LENGTH];

    // Read the file line by line
    while (fgets(line, sizeof(line), file)) {
        // Remove newline character at the end if present
        line[strcspn(line, "\n")] = '\0';

        // Split the line into fields
        int field_count = split_csv_line(line, fields);

        // Print the fields
        printf("Line: ");
        for (int i = 0; i < field_count; i++) {
            printf("[%s] ", fields[i]);
        }
        printf("\n");
    }

    fclose(file);
}

// Main function to run the CSV reader
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    read_csv_file(filename);
    return EXIT_SUCCESS;
}