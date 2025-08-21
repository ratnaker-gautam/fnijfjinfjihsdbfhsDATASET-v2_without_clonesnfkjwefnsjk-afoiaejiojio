//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 100

// Function to split a line into fields based on a delimiter
void split_line(char *line, char *fields[], const char *delimiter) {
    char *token = strtok(line, delimiter);
    int i = 0;

    while (token != NULL && i < MAX_NUM_FIELDS) {
        fields[i++] = token; // Store each field
        token = strtok(NULL, delimiter); // Get next token
    }
    fields[i] = NULL; // Terminate the array with NULL
}

// Function to read a CSV file and process its contents
void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open the file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char *fields[MAX_NUM_FIELDS];
    int line_number = 0;

    // Read each line and split into fields
    while (fgets(line, sizeof(line), file)) {
        line_number++;
        // Remove trailing newline character if present
        line[strcspn(line, "\n")] = 0;

        printf("Line %d: ", line_number);
        split_line(line, fields, ","); // Split fields using comma as delimiter

        // Print each field
        for (int i = 0; fields[i] != NULL; i++) {
            printf("Field %d: %s   ", i + 1, fields[i]);
        }
        printf("\n");
    }

    fclose(file);
}

// Function to create a sample CSV file for demonstration
void create_sample_csv(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Could not create the file");
        return;
    }

    // Writing sample data to the CSV file
    fprintf(file, "Name,Age,Occupation\n");
    fprintf(file, "Alice,30,Engineer\n");
    fprintf(file, "Bob,25,Designer\n");
    fprintf(file, "Charlie,35,Teacher\n");

    fclose(file);
}

int main() {
    const char *filename = "sample.csv";

    // Create a sample CSV file
    create_sample_csv(filename);
    printf("Sample CSV file created: %s\n", filename);

    // Read the CSV file
    read_csv(filename);

    return 0;
}