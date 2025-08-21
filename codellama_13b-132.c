//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: immersive
/*
 * Building a CSV Reader in C
 * ----------------------------
 * This program reads a CSV file and prints the data to the console.
 *
 * Usage:
 * 1. Compile the program with a C compiler (e.g. gcc).
 * 2. Run the program with the CSV file as an argument.
 *
 * Example:
 * $ ./csv_reader data.csv
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 10

int main(int argc, char *argv[]) {
    // Check if a CSV file is provided as an argument
    if (argc != 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    // Open the CSV file for reading
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    // Read the first line of the file
    char line[MAX_LINE_LENGTH];
    if (fgets(line, sizeof(line), file) == NULL) {
        printf("Error reading from file %s\n", argv[1]);
        fclose(file);
        return 1;
    }

    // Tokenize the first line to get the column names
    char *column_names[MAX_COLUMNS];
    int num_columns = 0;
    char *token = strtok(line, ",");
    while (token != NULL) {
        column_names[num_columns++] = token;
        token = strtok(NULL, ",");
    }

    // Read and print each line of the file
    while (fgets(line, sizeof(line), file) != NULL) {
        // Tokenize the line to get the values
        char *values[MAX_COLUMNS];
        int num_values = 0;
        token = strtok(line, ",");
        while (token != NULL) {
            values[num_values++] = token;
            token = strtok(NULL, ",");
        }

        // Print the values
        for (int i = 0; i < num_columns; i++) {
            printf("%s: %s\n", column_names[i], values[i]);
        }
    }

    // Close the file
    fclose(file);

    return 0;
}