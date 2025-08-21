//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold the CSV data
typedef struct {
    char **data;
    int num_rows;
    int num_cols;
} csv_data;

// Function to read a CSV file
csv_data *read_csv(const char *filename) {
    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }

    // Get the number of rows and columns in the file
    int num_rows = 0;
    int num_cols = 0;
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        num_rows++;
        char *ptr = line;
        while (*ptr != '\0') {
            if (*ptr == ',') {
                num_cols++;
            }
            ptr++;
        }
        num_cols++;
    }

    // Allocate memory for the data
    csv_data *data = malloc(sizeof(csv_data));
    if (data == NULL) {
        return NULL;
    }
    data->num_rows = num_rows;
    data->num_cols = num_cols;
    data->data = malloc(sizeof(char *) * num_rows);
    if (data->data == NULL) {
        free(data);
        return NULL;
    }
    for (int i = 0; i < num_rows; i++) {
        data->data[i] = malloc(sizeof(char) * 1024);
        if (data->data[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(data->data[j]);
            }
            free(data->data);
            free(data);
            return NULL;
        }
    }

    // Read the data from the file
    fseek(file, 0, SEEK_SET);
    int row = 0;
    int col = 0;
    while (fgets(line, sizeof(line), file)) {
        char *ptr = line;
        while (*ptr != '\0') {
            if (*ptr == ',') {
                data->data[row][col] = '\0';
                col++;
            } else {
                data->data[row][col] = *ptr;
            }
            ptr++;
        }
        data->data[row][col] = '\0';
        row++;
        col = 0;
    }

    // Close the file
    fclose(file);

    // Return the data
    return data;
}

// Function to free the memory allocated for the CSV data
void free_csv(csv_data *data) {
    for (int i = 0; i < data->num_rows; i++) {
        free(data->data[i]);
    }
    free(data->data);
    free(data);
}

// Function to print the CSV data
void print_csv(csv_data *data) {
    for (int i = 0; i < data->num_rows; i++) {
        for (int j = 0; j < data->num_cols; j++) {
            printf("%s ", data->data[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Read the CSV file
    csv_data *data = read_csv("data.csv");
    if (data == NULL) {
        printf("Error reading CSV file.\n");
        return 1;
    }

    // Print the CSV data
    print_csv(data);

    // Free the memory allocated for the CSV data
    free_csv(data);

    return 0;
}