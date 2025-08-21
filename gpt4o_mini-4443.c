//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function to trim trailing newline character
void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

// Function to read and parse a CSV line
void parse_csv_line(char *line) {
    char *fields[MAX_FIELDS];
    int field_count = 0;

    // Split the line into fields
    char *token = strtok(line, ",");
    while (token != NULL && field_count < MAX_FIELDS) {
        fields[field_count++] = token;
        token = strtok(NULL, ",");
    }

    // Print the fields in a tabular format
    for (int i = 0; i < field_count; i++) {
        printf("%-20s", fields[i]); // Adjust -20 for field width
    }
    printf("\n");
}

// Main function to handle CSV reading
int main(int argc, char *argv[]) {
    // Check if the file path has been provided
    if (argc < 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Unable to open file");
        return 1;
    }

    char line[MAX_LINE_LENGTH];

    // Read the header line if it exists
    if (fgets(line, sizeof(line), file)) {
        trim_newline(line);
        printf("CSV Header: %s\n", line);
        
        // Parse the header
        parse_csv_line(line);
    }

    // Read and parse the remaining lines
    while (fgets(line, sizeof(line), file)) {
        trim_newline(line);
        parse_csv_line(line);
    }

    // Close the file when done
    fclose(file);
    return 0;
}