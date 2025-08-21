//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

// Function to trim newline characters from the end of a string
void trim_newline(char *str) {
    char *pos;
    if ((pos = strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
}

// Function to parse a CSV line into fields
int parse_csv_line(char *line, char fields[MAX_COLUMNS][MAX_LINE_LENGTH]) {
    int column = 0;
    char *token = strtok(line, ",");
    
    while (token != NULL && column < MAX_COLUMNS) {
        strncpy(fields[column], token, MAX_LINE_LENGTH);
        fields[column][MAX_LINE_LENGTH - 1] = '\0'; // Ensure null-termination
        column++;
        token = strtok(NULL, ",");
    }
    
    return column; // Return the number of fields found
}

// Function to read a CSV file and display its contents
void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char fields[MAX_COLUMNS][MAX_LINE_LENGTH];
    
    int lineNumber = 0;
    while (fgets(line, sizeof(line), file)) {
        trim_newline(line); // Remove newline character
        int num_fields = parse_csv_line(line, fields);
        
        printf("Line %d:\n", lineNumber + 1);
        for (int i = 0; i < num_fields; i++) {
            printf("Column %d: %s\n", i + 1, fields[i]);
        }
        lineNumber++;
        printf("\n");
    }

    fclose(file);
}

// Main function to execute the CSV reader
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    read_csv(filename);

    return EXIT_SUCCESS;
}