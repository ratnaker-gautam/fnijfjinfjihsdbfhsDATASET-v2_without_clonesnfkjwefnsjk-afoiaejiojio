//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the data structure for a data point
typedef struct data_point {
    double x;
    double y;
} data_point;

// Define the function to read the data from a file
data_point *read_data(const char *filename, int *num_points) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // Read the number of data points
    fscanf(fp, "%d", num_points);

    // Allocate memory for the data points
    data_point *data = malloc(*num_points * sizeof(data_point));
    if (data == NULL) {
        perror("Error allocating memory");
        exit(EXIT_FAILURE);
    }

    // Read the data points
    for (int i = 0; i < *num_points; i++) {
        fscanf(fp, "%lf %lf", &data[i].x, &data[i].y);
    }

    // Close the file
    fclose(fp);

    return data;
}

// Define the function to print the data points
void print_data(data_point *data, int num_points) {
    for (int i = 0; i < num_points; i++) {
        printf("(%lf, %lf)\n", data[i].x, data[i].y);
    }
}

// Define the function to calculate the mean of the data points
double mean(data_point *data, int num_points) {
    double sum = 0;
    for (int i = 0; i < num_points; i++) {
        sum += data[i].x;
    }
    return sum / num_points;
}

// Define the function to calculate the standard deviation of the data points
double stddev(data_point *data, int num_points) {
    double mean_x = mean(data, num_points);
    double sum_sq_diff = 0;
    for (int i = 0; i < num_points; i++) {
        sum_sq_diff += pow(data[i].x - mean_x, 2);
    }
    return sqrt(sum_sq_diff / (num_points - 1));
}

// Define the function to perform linear regression on the data points
double *linear_regression(data_point *data, int num_points) {
    double *params = malloc(2 * sizeof(double));
    if (params == NULL) {
        perror("Error allocating memory");
        exit(EXIT_FAILURE);
    }

    // Calculate the mean of the data points
    double mean_x = mean(data, num_points);
    double mean_y = mean(data, num_points);

    // Calculate the slope of the line
    double sum_xy = 0;
    double sum_sq_x = 0;
    for (int i = 0; i < num_points; i++) {
        sum_xy += (data[i].x - mean_x) * (data[i].y - mean_y);
        sum_sq_x += pow(data[i].x - mean_x, 2);
    }
    params[0] = sum_xy / sum_sq_x;

    // Calculate the intercept of the line
    params[1] = mean_y - params[0] * mean_x;

    return params;
}

// Define the main function
int main() {
    // Read the data from a file
    const char *filename = "data.txt";
    int num_points;
    data_point *data = read_data(filename, &num_points);

    // Print the data points
    printf("Data points:\n");
    print_data(data, num_points);

    // Calculate the mean of the data points
    double mean_x = mean(data, num_points);
    printf("Mean x: %lf\n", mean_x);

    // Calculate the standard deviation of the data points
    double stddev_x = stddev(data, num_points);
    printf("Standard deviation x: %lf\n", stddev_x);

    // Perform linear regression on the data points
    double *params = linear_regression(data, num_points);
    printf("Linear regression parameters:\n");
    printf("Slope: %lf\n", params[0]);
    printf("Intercept: %lf\n", params[1]);

    // Free the allocated memory
    free(data);
    free(params);

    return 0;
}