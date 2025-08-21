//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define DATASET_SIZE 1000

// Structure to hold the data points
typedef struct {
    double x;
    double y;
} data_point_t;

// Function to generate a dataset
void generate_dataset(data_point_t *dataset, int size) {
    int i;
    for (i = 0; i < size; i++) {
        dataset[i].x = (double)i / 10.0;
        dataset[i].y = sin((double)i / 10.0) + 0.5;
    }
}

// Function to perform linear regression
void perform_linear_regression(data_point_t *dataset, int size) {
    int i;
    double mean_x = 0, mean_y = 0, sum_x = 0, sum_y = 0, sum_xy = 0;
    for (i = 0; i < size; i++) {
        sum_x += dataset[i].x;
        sum_y += dataset[i].y;
        sum_xy += dataset[i].x * dataset[i].y;
        mean_x += dataset[i].x;
        mean_y += dataset[i].y;
    }
    double slope = (sum_y - mean_y) / (sum_x - mean_x);
    double intercept = mean_y - slope * mean_x;
    printf("Slope: %f\nIntercept: %f\n", slope, intercept);
}

// Function to perform polynomial regression
void perform_polynomial_regression(data_point_t *dataset, int size, int degree) {
    int i;
    double mean_x = 0, mean_y = 0, sum_x = 0, sum_y = 0, sum_xy = 0, sum_x_squared = 0, sum_y_squared = 0;
    for (i = 0; i < size; i++) {
        sum_x += dataset[i].x;
        sum_y += dataset[i].y;
        sum_xy += dataset[i].x * dataset[i].y;
        sum_x_squared += dataset[i].x * dataset[i].x;
        sum_y_squared += dataset[i].y * dataset[i].y;
        mean_x += dataset[i].x;
        mean_y += dataset[i].y;
    }
    double slope = 0, intercept = 0;
    for (int j = 0; j < degree; j++) {
        slope += (sum_xy - sum_x * mean_y) / (sum_x_squared - mean_x * mean_x);
        intercept += (sum_y - mean_y) / (sum_x - mean_x);
    }
    slope /= degree;
    intercept /= degree;
    printf("Slope: %f\nIntercept: %f\n", slope, intercept);
}

int main() {
    data_point_t dataset[DATASET_SIZE];
    generate_dataset(dataset, DATASET_SIZE);
    perform_linear_regression(dataset, DATASET_SIZE);
    perform_polynomial_regression(dataset, DATASET_SIZE, 2);
    return 0;
}