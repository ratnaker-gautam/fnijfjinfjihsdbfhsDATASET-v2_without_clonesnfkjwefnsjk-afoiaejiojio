//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A dynamic CSV reader
// Reads a CSV file and stores the data in a dynamic array of strings

// Define the maximum number of columns in the CSV file
#define MAX_COLUMNS 10

// Define the maximum length of a line in the CSV file
#define MAX_LINE_LENGTH 1024

// Define the maximum number of lines in the CSV file
#define MAX_LINES 1000

// Define the delimiter used in the CSV file
#define DELIMITER ','

// Create a struct to store the data from the CSV file
typedef struct {
    char **data;
    int num_columns;
    int num_lines;
} csv_data;

// Create a function to read the CSV file
csv_data read_csv(char *filename) {
    // Open the CSV file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening CSV file");
        exit(1);
    }

    // Get the number of lines in the CSV file
    int num_lines = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        num_lines++;
    }

    // Get the number of columns in the CSV file
    int num_columns = 0;
    char *line_ptr = line;
    while (*line_ptr != '\n') {
        if (*line_ptr == DELIMITER) {
            num_columns++;
        }
        line_ptr++;
    }
    num_columns++;

    // Allocate memory for the data
    csv_data data;
    data.data = malloc(sizeof(char *) * num_lines * num_columns);
    if (data.data == NULL) {
        perror("Error allocating memory for CSV data");
        exit(1);
    }

    // Read the data from the CSV file
    rewind(file);
    int i = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        // Get the columns
        char *columns[MAX_COLUMNS];
        int num_columns = 0;
        char *line_ptr = line;
        while (*line_ptr != '\n') {
            if (*line_ptr == DELIMITER) {
                columns[num_columns++] = line_ptr + 1;
            }
            line_ptr++;
        }
        columns[num_columns] = line_ptr + 1;

        // Copy the columns to the data array
        for (int j = 0; j < num_columns; j++) {
            data.data[i * num_columns + j] = strdup(columns[j]);
        }

        i++;
    }

    // Close the CSV file
    fclose(file);

    // Return the data
    data.num_columns = num_columns;
    data.num_lines = num_lines;
    return data;
}

// Create a function to free the memory allocated for the CSV data
void free_csv_data(csv_data data) {
    // Free the data
    for (int i = 0; i < data.num_lines * data.num_columns; i++) {
        free(data.data[i]);
    }
    free(data.data);
}

// Create a function to print the CSV data
void print_csv_data(csv_data data) {
    // Print the data
    for (int i = 0; i < data.num_lines; i++) {
        for (int j = 0; j < data.num_columns; j++) {
            printf("%s", data.data[i * data.num_columns + j]);
            if (j < data.num_columns - 1) {
                printf("%c", DELIMITER);
            }
        }
        printf("\n");
    }
}

// Create a function to test the CSV reader
void test_csv_reader() {
    // Read the CSV file
    csv_data data = read_csv("data.csv");

    // Print the CSV data
    print_csv_data(data);

    // Free the memory allocated for the CSV data
    free_csv_data(data);
}

// Main function
int main() {
    // Test the CSV reader
    test_csv_reader();

    return 0;
}