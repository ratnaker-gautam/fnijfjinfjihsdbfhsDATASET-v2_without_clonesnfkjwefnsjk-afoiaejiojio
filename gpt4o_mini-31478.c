//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_COLS 100
#define LINE_LENGTH 256

typedef struct {
    double values[MAX_LINES];
    int count;
} ColumnData;

// Function to compute the mean of an array
double compute_mean(double *data, int count) {
    double sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += data[i];
    }
    return sum / count;
}

// Function to compare two doubles for qsort
int compare(const void *a, const void *b) {
    return (*(double *)a - *(double *)b);
}

// Function to compute the median of an array
double compute_median(double *data, int count) {
    qsort(data, count, sizeof(double), compare);
    if (count % 2 == 0) {
        return (data[count / 2 - 1] + data[count / 2]) / 2.0;
    } else {
        return data[count / 2];
    }
}

// Function to read data from CSV file
int read_csv(const char *filename, ColumnData *col_data, int col_index) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        return -1;
    }

    char line[LINE_LENGTH];
    int line_count = 0;

    while (fgets(line, LINE_LENGTH, file)) {
        char *token = strtok(line, ",");
        int current_col = 0;

        while (token != NULL) {
            if (current_col == col_index) {
                col_data->values[line_count] = atof(token);
                line_count++;
                break; // Only need the specific column value
            }
            token = strtok(NULL, ",");
            current_col++;
        }
    }

    col_data->count = line_count;
    fclose(file);
    return line_count;
}

// Main function
int main() {
    char *filename = "data.csv";
    int column_index = 1; // Specify the column of interest (0-based index)

    ColumnData col_data;
    col_data.count = 0;

    int num_lines = read_csv(filename, &col_data, column_index);
    if (num_lines < 0) {
        return EXIT_FAILURE; // Error reading file
    }

    if (col_data.count == 0) {
        fprintf(stderr, "No data found in specified column.\n");
        return EXIT_FAILURE;
    }

    double mean = compute_mean(col_data.values, col_data.count);
    double median = compute_median(col_data.values, col_data.count);

    printf("Mean of column %d: %.2f\n", column_index, mean);
    printf("Median of column %d: %.2f\n", column_index, median);

    return EXIT_SUCCESS;
}