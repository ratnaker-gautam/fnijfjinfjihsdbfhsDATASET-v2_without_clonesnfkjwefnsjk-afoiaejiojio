//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read CSV file
void read_csv(FILE *file, int *rows, int *cols, char ***data) {
    char line[1024];
    char *token;

    // Count number of rows and columns
    *rows = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (*rows == 0) {
            // Count number of columns in first row
            *cols = 0;
            token = strtok(line, ",");
            while (token!= NULL) {
                (*cols)++;
                token = strtok(NULL, ",");
            }
        }
        (*rows)++;
    }
    rewind(file);

    // Allocate memory for data array
    *data = (char **)malloc(*rows * sizeof(char *));
    for (int i = 0; i < *rows; i++) {
        (*data)[i] = (char *)malloc((*cols) * sizeof(char));
    }

    // Read CSV file into data array
    rewind(file);
    for (int i = 0; i < *rows; i++) {
        if (fgets(line, sizeof(line), file)!= NULL) {
            token = strtok(line, ",");
            int j = 0;
            while (token!= NULL) {
                strcpy((*data)[i] + j * (*cols), token);
                j++;
                token = strtok(NULL, ",");
            }
        }
    }
}

// Function to print CSV data
void print_csv(int rows, int cols, char **data) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%s ", data[i] + j * cols);
        }
        printf("\n");
    }
}

// Example usage
int main() {
    FILE *file;
    file = fopen("example.csv", "r");

    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    int rows, cols;
    char **data;
    read_csv(file, &rows, &cols, &data);

    printf("CSV Data:\n");
    print_csv(rows, cols, data);

    for (int i = 0; i < rows; i++) {
        free(data[i]);
    }
    free(data);

    fclose(file);

    return 0;
}