//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rows and columns in the CSV file
#define MAX_ROWS 1000
#define MAX_COLS 100

// Define the delimiter character used in the CSV file
#define DELIMITER ','

// Define the file path of the CSV file
#define FILE_PATH "data.csv"

// Define the structure of a CSV row
typedef struct {
    char *data[MAX_COLS];
    int num_cols;
} csv_row;

// Define the structure of a CSV file
typedef struct {
    csv_row rows[MAX_ROWS];
    int num_rows;
} csv_file;

// Read a CSV file into a CSV file structure
csv_file *read_csv(char *file_path) {
    // Open the CSV file
    FILE *fp = fopen(file_path, "r");
    if (fp == NULL) {
        perror("Error opening CSV file");
        return NULL;
    }

    // Allocate memory for the CSV file structure
    csv_file *csv = malloc(sizeof(csv_file));
    if (csv == NULL) {
        perror("Error allocating memory for CSV file");
        fclose(fp);
        return NULL;
    }

    // Read the CSV file line by line
    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        // Parse the CSV line into a CSV row
        csv_row row;
        row.num_cols = 0;
        char *token = strtok(line, DELIMITER);
        while (token != NULL) {
            row.data[row.num_cols] = malloc(strlen(token) + 1);
            strcpy(row.data[row.num_cols], token);
            row.num_cols++;
            token = strtok(NULL, DELIMITER);
        }

        // Add the CSV row to the CSV file
        csv->rows[csv->num_rows] = row;
        csv->num_rows++;
    }

    // Close the CSV file
    fclose(fp);

    // Return the CSV file structure
    return csv;
}

// Print a CSV file to the console
void print_csv(csv_file *csv) {
    // Print the CSV file header
    printf("CSV File:\n");
    printf("%d rows, %d columns\n", csv->num_rows, csv->rows[0].num_cols);

    // Print the CSV file data
    for (int i = 0; i < csv->num_rows; i++) {
        csv_row row = csv->rows[i];
        for (int j = 0; j < row.num_cols; j++) {
            printf("%s,", row.data[j]);
        }
        printf("\n");
    }
}

// Free the memory allocated for a CSV file
void free_csv(csv_file *csv) {
    // Free the memory allocated for each CSV row
    for (int i = 0; i < csv->num_rows; i++) {
        csv_row row = csv->rows[i];
        for (int j = 0; j < row.num_cols; j++) {
            free(row.data[j]);
        }
    }

    // Free the memory allocated for the CSV file structure
    free(csv);
}

// Main function
int main() {
    // Read the CSV file into a CSV file structure
    csv_file *csv = read_csv(FILE_PATH);
    if (csv == NULL) {
        return 1;
    }

    // Print the CSV file to the console
    print_csv(csv);

    // Free the memory allocated for the CSV file
    free_csv(csv);

    return 0;
}