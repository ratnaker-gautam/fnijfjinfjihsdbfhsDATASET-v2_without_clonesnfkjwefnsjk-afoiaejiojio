//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to read a CSV file and store data in a 2D array
void readCSV(const char* filename, double** data) {
    FILE* file = fopen(filename, "r");
    char* line = NULL;
    size_t len = 0;
    ssize_t read;

    // Initialize 2D array with size (number of rows, number of columns)
    int rows = 0, cols = 0;
    while ((read = getline(&line, &len, file)) != -1) {
        // Count number of rows and columns
        rows++;
        cols = strcspn(line, ",");

        // Allocate memory for 2D array
        data[rows] = realloc(data[rows], sizeof(double[cols]));

        // Store data in 2D array
        for (int i = 0; i < cols; i++) {
            data[rows][i] = strtof(line + i, NULL);
        }
    }

    // Handle errors
    if (ferror(file)) {
        perror("Error reading CSV file");
    }

    // Close file
    fclose(file);
}

int main() {
    // Define file name and allocate memory for 2D array
    const char* filename = "data.csv";
    double** data = malloc(sizeof(double*) * 10);

    // Read CSV file and store data in 2D array
    readCSV(filename, data);

    // Print data
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%.2f,", data[i][j]);
        }
        printf("\n");
    }

    // Free memory
    for (int i = 0; i < 10; i++) {
        free(data[i]);
    }
    free(data);

    return 0;
}