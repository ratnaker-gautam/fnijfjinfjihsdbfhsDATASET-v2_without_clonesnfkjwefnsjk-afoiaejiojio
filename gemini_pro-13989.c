//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom CSV reader function
struct csv_data {
    char **data;
    int num_rows;
    int num_cols;
};

struct csv_data read_csv(const char *filename) {
    // Open the CSV file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // Get the number of rows and columns in the CSV file
    int num_rows = 0;
    int num_cols = 0;
    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        // Count the number of rows
        num_rows++;

        // Count the number of columns in the current row
        int col = 0;
        char *token = strtok(line, ",");
        while (token != NULL) {
            col++;
            token = strtok(NULL, ",");
        }

        // Update the maximum number of columns
        if (col > num_cols) {
            num_cols = col;
        }
    }

    // Rewind the file pointer to the beginning of the file
    rewind(fp);

    // Allocate memory for the CSV data
    char **data = malloc(sizeof(char *) * num_rows);
    for (int i = 0; i < num_rows; i++) {
        data[i] = malloc(sizeof(char) * 1024);
    }

    // Read the CSV data into the array
    int row = 0;
    while (fgets(line, sizeof(line), fp)) {
        // Parse the line into columns
        int col = 0;
        char *token = strtok(line, ",");
        while (token != NULL) {
            strcpy(data[row][col], token);
            col++;
            token = strtok(NULL, ",");
        }

        // Increment the row count
        row++;
    }

    // Close the CSV file
    fclose(fp);

    // Return the CSV data
    struct csv_data csv_data = {
        .data = data,
        .num_rows = num_rows,
        .num_cols = num_cols
    };
    return csv_data;
}

// Free the memory allocated for the CSV data
void free_csv_data(struct csv_data *csv_data) {
    for (int i = 0; i < csv_data->num_rows; i++) {
        free(csv_data->data[i]);
    }
    free(csv_data->data);
}

// Print the CSV data
void print_csv_data(struct csv_data *csv_data) {
    for (int i = 0; i < csv_data->num_rows; i++) {
        for (int j = 0; j < csv_data->num_cols; j++) {
            printf("%s", csv_data->data[i][j]);
            if (j < csv_data->num_cols - 1) {
                printf(",");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Read the CSV file
    struct csv_data csv_data = read_csv("data.csv");

    // Print the CSV data
    print_csv_data(&csv_data);

    // Free the memory allocated for the CSV data
    free_csv_data(&csv_data);

    return 0;
}