//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ROWS 1000
#define MAX_COLUMNS 10

void read_data(const char *filename, double data[MAX_ROWS][MAX_COLUMNS], int *num_rows, int *num_columns) {
    FILE *file = fopen(filename, "r");
    char line[MAX_LINE_LENGTH];
    *num_rows = 0;
    *num_columns = 0;

    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, ",");

        int column = 0;
        while (token != NULL) {
            // Convert string to double and store in data array
            data[*num_rows][column++] = atof(token);
            token = strtok(NULL, ",");
        }

        if (*num_columns == 0) {
            *num_columns = column;  // First row defines number of columns
        }
        
        (*num_rows)++;
    }

    fclose(file);
}

double calculate_mean(double data[], int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += data[i];
    }
    return sum / size;
}

double calculate_std_dev(double data[], int size, double mean) {
    double sum_squared_diff = 0.0;
    for (int i = 0; i < size; i++) {
        sum_squared_diff += (data[i] - mean) * (data[i] - mean);
    }
    return sqrt(sum_squared_diff / size);
}

void detect_outliers(double data[], int size, double mean, double std_dev, double threshold) {
    printf("Potential Outliers:\n");
    for (int i = 0; i < size; i++) {
        if (fabs(data[i] - mean) > threshold * std_dev) {
            printf("Outlier: %f\n", data[i]);
        }
    }
}

int main() {
    double data[MAX_ROWS][MAX_COLUMNS];
    int num_rows = 0, num_columns = 0;

    const char *filename = "data.csv";  // Change this filename as needed
    read_data(filename, data, &num_rows, &num_columns);

    for (int col = 0; col < num_columns; col++) {
        double column_data[MAX_ROWS];
        for (int row = 0; row < num_rows; row++) {
            column_data[row] = data[row][col];
        }

        double mean = calculate_mean(column_data, num_rows);
        double std_dev = calculate_std_dev(column_data, num_rows, mean);
        
        printf("Column %d: Mean = %f, Standard Deviation = %f\n", col + 1, mean, std_dev);
        detect_outliers(column_data, num_rows, mean, std_dev, 2.0);  // 2.0 is the threshold
    }

    return 0;
}